#!/usr/bin/env python3

###
# Downloads various tools from GitHub releases.
#
# Usage:
#   python3 tools/download_tool.py wibo build/tools/wibo --tag 1.0.0
#
# If changes are made, please submit a PR to
# https://github.com/encounter/dtk-template
###

import argparse
import io
import os
import platform
import shutil
import stat
import subprocess
import urllib.request
import zipfile
from typing import Callable, Dict
from pathlib import Path


def binutils_url(tag):
    uname = platform.uname()
    system = uname.system.lower()
    arch = uname.machine.lower()
    if system == "darwin":
        system = "macos"
        arch = "universal"
    elif arch == "amd64":
        arch = "x86_64"

    repo = "https://github.com/encounter/gc-wii-binutils"
    return f"{repo}/releases/download/{tag}/{system}-{arch}.zip"


def compilers_url(tag: str) -> str:
    return f"https://files.decomp.dev/compilers_{tag}.zip"


def dtk_url(tag: str) -> str:
    uname = platform.uname()
    suffix = ""
    system = uname.system.lower()
    if system == "darwin":
        system = "macos"
    elif system == "windows":
        suffix = ".exe"
    arch = uname.machine.lower()
    if arch == "amd64":
        arch = "x86_64"

    repo = "https://github.com/encounter/decomp-toolkit"
    return f"{repo}/releases/download/{tag}/dtk-{system}-{arch}{suffix}"


def objdiff_cli_url(tag: str) -> str:
    uname = platform.uname()
    suffix = ""
    system = uname.system.lower()
    if system == "darwin":
        system = "macos"
    elif system == "windows":
        suffix = ".exe"
    arch = uname.machine.lower()
    if arch == "amd64":
        arch = "x86_64"

    repo = "https://github.com/encounter/objdiff"
    return f"{repo}/releases/download/{tag}/objdiff-cli-{system}-{arch}{suffix}"


def sjiswrap_url(tag: str) -> str:
    repo = "https://github.com/encounter/sjiswrap"
    return f"{repo}/releases/download/{tag}/sjiswrap-windows-x86.exe"


def wibo_url(tag: str) -> str:
    uname = platform.uname()
    arch = uname.machine.lower()
    system = uname.system.lower()
    if system == "darwin":
        arch = "macos"

    repo = "https://github.com/decompals/wibo"
    return f"{repo}/releases/download/{tag}/wibo-{arch}"


TOOLS: Dict[str, Callable[[str], str]] = {
    "binutils": binutils_url,
    "compilers": compilers_url,
    "dtk": dtk_url,
    "objdiff-cli": objdiff_cli_url,
    "sjiswrap": sjiswrap_url,
    "wibo": wibo_url,
}


def stamp_path(output: Path) -> Path:
    """Where the installed tag is recorded: beside the tool, never inside a tool directory (that
    would change its mtime). Resolved through symlinks, so worktrees that share one tools
    directory also share its stamps."""
    real = Path(os.path.realpath(output))
    return real.parent / f".{real.name}.tag"


def installed_tag(output: Path) -> "str | None":
    """Tag of the tool already at `output`, or None when it has to be downloaded.

    A tool without a stamp (installed before stamps existed, or given to us by another checkout)
    is adopted when it reports the wanted version, or cannot be asked."""
    real = Path(os.path.realpath(output))
    if real.is_dir():
        if not any(real.iterdir()):
            return None
    elif not real.is_file() or real.stat().st_size == 0:
        return None
    try:
        return stamp_path(output).read_text().strip()
    except OSError:
        return ""


def reports_version(output: Path, tag: str) -> bool:
    """False only when the tool runs and names another version."""
    real = Path(os.path.realpath(output))
    if real.is_dir() or real.suffix == ".exe":
        return True
    try:
        p = subprocess.run([str(real), "--version"], stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                           stdin=subprocess.DEVNULL, timeout=20, text=True)
    except (OSError, subprocess.SubprocessError):
        return True
    return p.returncode != 0 or tag.lstrip("v") in p.stdout.split()


def write_stamp(output: Path, tag: str) -> None:
    path = stamp_path(output)
    try:
        tmp = path.with_name(f"{path.name}.tmp{os.getpid()}")
        tmp.write_text(tag + "\n")
        os.replace(tmp, path)
    except OSError:
        pass  # read-only shared directory: the tool is checked again next time


def up_to_date(output: Path, tag: str) -> bool:
    """True when nothing has to be downloaded. Never writes or touches the tool itself: its mtime
    is what every worktree's ninja compares against."""
    have = installed_tag(output)
    if have is None:
        return False
    if have == tag:
        return True
    if have == "" and reports_version(output, tag):
        write_stamp(output, tag)
        return True
    return False


def download(url, response, output) -> None:
    """Install without ever opening an installed file for writing: other worktrees may be running
    it (ETXTBSY) or reading it. New files are written beside the target and renamed over it."""
    real = Path(os.path.realpath(output))
    real.parent.mkdir(parents=True, exist_ok=True)
    tmp = real.with_name(f".{real.name}.tmp{os.getpid()}")
    if url.endswith(".zip"):
        data = io.BytesIO(response.read())
        shutil.rmtree(tmp, ignore_errors=True)
        try:
            with zipfile.ZipFile(data) as f:
                f.extractall(tmp)
            real.mkdir(parents=True, exist_ok=True)
            for root, _, files in os.walk(tmp):
                dest = real / os.path.relpath(root, tmp)
                dest.mkdir(parents=True, exist_ok=True)
                for name in files:
                    src = os.path.join(root, name)
                    os.chmod(src, 0o755)  # Make all files executable
                    os.replace(src, dest / name)
        finally:
            shutil.rmtree(tmp, ignore_errors=True)
        os.utime(real)  # Update dir modtime
    else:
        try:
            with open(tmp, "wb") as f:
                shutil.copyfileobj(response, f)
            st = os.stat(tmp)
            os.chmod(tmp, st.st_mode | stat.S_IEXEC)
            os.replace(tmp, real)
        finally:
            if os.path.exists(tmp):
                os.remove(tmp)


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("tool", help="Tool name")
    parser.add_argument("output", type=Path, help="output file path")
    parser.add_argument("--tag", help="GitHub tag", required=True)
    args = parser.parse_args()

    url = TOOLS[args.tool](args.tag)
    output = Path(args.output)

    if up_to_date(output, args.tag):
        print(f"{output} is up to date ({args.tag})")
        return

    print(f"Downloading {url} to {output}")
    req = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
    try:
        with urllib.request.urlopen(req) as response:
            download(url, response, output)
        write_stamp(output, args.tag)
    except urllib.error.URLError as e:
        if str(e).find("CERTIFICATE_VERIFY_FAILED") == -1:
            raise e
        try:
            import certifi
            import ssl
        except ImportError:
            print(
                '"certifi" module not found. Please install it using "python -m pip install certifi".'
            )
            return

        with urllib.request.urlopen(
            req, context=ssl.create_default_context(cafile=certifi.where())
        ) as response:
            download(url, response, output)
        write_stamp(output, args.tag)


if __name__ == "__main__":
    main()
