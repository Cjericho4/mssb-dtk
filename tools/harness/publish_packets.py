#!/usr/bin/env python3
"""Publish a local packet index, its packets, and their referenced artifacts into shared dh state."""
import argparse
import fcntl
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

REF = re.compile(r"^(Speculative C \([^)]+\)|Alternative with original header types|Verified patch|Diagnostics): (.+)$")
NOTE_FILES = ("attempts/index.json", "switches/receipt.json")


def inside(root, path):
    path = path.resolve(strict=True)
    if root not in path.parents or not path.is_file():
        raise ValueError(f"file outside the packet export: {path}")
    return path


def collect_note(root, path, commit, assets):
    raw = inside(root, root / path).read_bytes()
    note = json.loads(raw)
    if not isinstance(note, dict) or note.get("commit", commit) != commit:
        raise ValueError(f"unexpected evidence snapshot: {path}")
    if path == Path("switches/receipt.json"):
        # The receipt's case-table sources describe the original build. Its drafts are
        # actual export files, addressed relative to the same root as packet-index.json.
        for result in note.get("results", []):
            if result.get("draft") is None:
                continue
            draft = Path(result["draft"])
            if (draft.parts[:2] != ("switches", "drafts") or ".." in draft.parts
                    or draft.suffix != ".c"):
                raise ValueError(f"invalid switch receipt draft path: {draft}")
            if draft not in assets:
                source = inside(root, root / draft)
                if source.suffix != ".c":
                    raise ValueError(f"unexpected switch receipt draft: {source}")
                content = source.read_bytes()
                if b"\0" in content:
                    raise ValueError(f"binary switch receipt draft: {draft}")
                content.decode("utf-8")
                assets[draft] = content
    # Paths in the attempt index refer to repository files and line numbers at its
    # recorded Git commit. Preserving the receipt verbatim preserves that provenance.
    assets[path] = raw


def collect(index_path):
    root = index_path.parent.resolve(strict=True)
    data = json.loads(inside(root, index_path).read_bytes())
    commit = data.get("commit")
    if data.get("schema_version") != 1 or not isinstance(commit, str) or not re.fullmatch(r"[0-9a-f]{40}", commit):
        raise ValueError("expected a version 1 index and full snapshot commit")
    packets, assets = {}, {}
    for functions in data["functions"].values():
        for entry in functions.values():
            rel = Path(entry["packet"])
            if rel.is_absolute() or ".." in rel.parts or rel.parts[:1] != ("packets",) or rel.suffix != ".txt":
                raise ValueError(f"invalid packet path: {rel}")
            if rel in packets:
                raise ValueError(f"duplicate packet path: {rel}")
            lines = []
            for line in inside(root, root / rel).read_text(encoding="utf-8").splitlines():
                ref = REF.fullmatch(line)
                if ref:
                    asset = inside(root, root / ref[2])
                    ext = asset.suffix
                    if ext not in (".c", ".txt", ".patch"):
                        raise ValueError(f"unexpected packet artifact: {asset}")
                    content = asset.read_bytes()
                    name = Path("artifacts") / (hashlib.sha256(content).hexdigest() + ext)
                    assets[name] = content
                    lines.append((ref[1] + ": ", name, ""))
                else:
                    note = next((n for n in NOTE_FILES if n in line), None)
                    if note:
                        path = Path(note)
                        if path not in assets:
                            collect_note(root, path, commit, assets)
                        before, after = line.split(note, 1)
                        lines.append((before, path, after))
                    else:
                        lines.append((line, None, ""))
            packets[rel] = lines
    if not packets:
        raise ValueError("empty packet export")
    return data, packets, assets


def publish(index_path, library):
    data, packets, assets = collect(index_path)
    library.mkdir(parents=True, exist_ok=True)
    library = library.resolve()
    index = (json.dumps(data, ensure_ascii=False, sort_keys=True) + "\n").encode()
    fingerprint = hashlib.sha256(index)
    for rel, lines in sorted(packets.items()):
        fingerprint.update(json.dumps([str(rel), [(s, str(p) if p else None, t) for s, p, t in lines]],
                                      ensure_ascii=False).encode())
    for rel, content in sorted(assets.items()):
        fingerprint.update(str(rel).encode() + b"\0" + hashlib.sha256(content).digest())
    name = data["commit"][:12] + "-" + fingerprint.hexdigest()[:20]
    generation = library / name
    with (library / ".publish.lock").open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        with tempfile.TemporaryDirectory(dir=library, prefix=".publish-") as temp:
            temporary = Path(temp)
            if not generation.is_dir():
                stage = temporary / "generation"
                stage.mkdir()
                for rel, lines in packets.items():
                    dest = stage / rel
                    dest.parent.mkdir(parents=True, exist_ok=True)
                    dest.write_text("".join(s + (str(generation / p) if p else "") + t + "\n"
                                            for s, p, t in lines), encoding="utf-8")
                for rel, content in assets.items():
                    dest = stage / rel
                    dest.parent.mkdir(parents=True, exist_ok=True)
                    dest.write_bytes(content)
                (stage / "packet-index.json").write_bytes(index)
                stage.rename(generation)
            current = temporary / "current"
            current.symlink_to(name, target_is_directory=True)
            os.replace(current, library / "current")
    return generation, len(packets)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("index", type=Path)
    args = parser.parse_args()
    state = os.environ.get("DH_STATE")
    if not state:
        directory = subprocess.check_output(["git", "rev-parse", "--git-common-dir"], text=True).strip()
        state = Path(directory) / "dh"
    try:
        generation, count = publish(args.index, Path(state) / "packet-library")
    except (ValueError, KeyError, TypeError, AttributeError, OSError) as error:
        parser.exit(1, f"publish-packets error={str(error)!r}\n")
    print(f"publish-packets packets={count} generation={generation}")


if __name__ == "__main__":
    main()
