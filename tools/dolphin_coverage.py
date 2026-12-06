#!/usr/bin/env python3
"""Per-game-state function coverage via Dolphin's GDB stub.

Arms an execution breakpoint on every function entry, removes each one on its
first hit, and records which functions ran under each user-supplied state
label. Results map to source files through the splits, giving a
file-by-state table that shows which files run in which game states.

Usage (run in your own terminal so you can type state labels):
    1. Start Dolphin with the GDB stub enabled (see docs/dolphin_coverage.md):
         python tools/dolphin_coverage.py launch --dolphin <Dolphin exe> --iso <MSSB iso>
    2. In a second terminal: python tools/dolphin_coverage.py run --out coverage.json
    3. Play. Type a label + Enter whenever the game state changes
       (e.g. "menu", "exhibition", "challenge", "toy_field"). Type "quit" to
       save and exit.
    4. python tools/dolphin_coverage.py report coverage.json > coverage.md

Coverage is first-hit per label: labels are independent, so revisiting a state
under a new label re-arms every breakpoint.
"""
import argparse
import json
import os
import re
import socket
import struct
import subprocess
import sys
import threading
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CFG = ROOT / "config" / "GYQE01"
REL_DIR = ROOT / "orig" / "GYQE01" / "files"
MODULES = {  # name -> (config dir, rel file, module id)
    "dol": (CFG, None, None),
    "game": (CFG / "game", REL_DIR / "game.rel", 3),
    "menus": (CFG / "menus", REL_DIR / "menus.rel", 2),
    "debug": (CFG / "debug", REL_DIR / "debug.rel", 1),
}
OS_MODULE_HEAD = 0x800030C8  # OSModuleQueue.head in low memory

SYM_RE = re.compile(r"^(\S+)\s*=\s*(\.\w+):(0x[0-9A-Fa-f]+);\s*//\s*type:function\s+size:(0x[0-9A-Fa-f]+)")
SPLIT_FILE_RE = re.compile(r"^(\S.*):\s*$")
SPLIT_SEC_RE = re.compile(r"^\s+(\.\w+)\s+start:(0x[0-9A-Fa-f]+)\s+end:(0x[0-9A-Fa-f]+)")


def load_functions(cfg_dir):
    """(name, section, addr) for every function symbol."""
    out = []
    for line in (cfg_dir / "symbols.txt").read_text().splitlines():
        m = SYM_RE.match(line)
        if m:
            out.append((m.group(1), m.group(2), int(m.group(3), 16)))
    return out


def load_text_splits(cfg_dir):
    """[(start, end, source file)] for every code section (.text/.init)."""
    ranges, cur = [], None
    for line in (cfg_dir / "splits.txt").read_text().splitlines():
        if line.startswith("Sections:"):
            cur = None
            continue
        m = SPLIT_FILE_RE.match(line)
        if m and not line.startswith("\t"):
            cur = m.group(1)
            continue
        m = SPLIT_SEC_RE.match(line)
        if m and cur and m.group(1) in (".text", ".init"):
            ranges.append((int(m.group(2), 16), int(m.group(3), 16), cur))
    return sorted(ranges)


def file_for(ranges, addr):
    for s, e, f in ranges:
        if s <= addr < e:
            return f
    return "(unsplit)"


# --------------------------------------------------------------- GDB RSP ---
class Rsp:
    def __init__(self, host, port):
        self.s = socket.create_connection((host, port), timeout=10)
        self.s.settimeout(None)
        self.buf = b""

    def _raw(self, n=4096):
        d = self.s.recv(n)
        if not d:
            raise ConnectionError("Dolphin closed the GDB connection")
        return d

    def send(self, payload):
        cs = sum(payload.encode()) & 0xFF
        self.s.sendall(b"$" + payload.encode() + b"#" + b"%02x" % cs)

    def interrupt(self):
        self.s.sendall(b"\x03")

    def recv(self):
        """Next packet payload (acks the sender). Skips '+'/'-' acks."""
        while True:
            i = self.buf.find(b"$")
            if i >= 0:
                j = self.buf.find(b"#", i)
                if j >= 0 and len(self.buf) >= j + 3:
                    payload = self.buf[i + 1:j].decode(errors="replace")
                    self.buf = self.buf[j + 3:]
                    self.s.sendall(b"+")
                    return payload
            self.buf += self._raw()

    def settle(self):
        """Discard stray packets the stub sends after an interrupt (it emits
        an extra empty reply that would otherwise shift every later answer)."""
        time.sleep(0.15)
        self.s.setblocking(False)
        try:
            while True:
                if not self.s.recv(4096):
                    break
        except (BlockingIOError, OSError):
            pass
        finally:
            self.s.setblocking(True)
        self.buf = b""

    def cmd(self, payload):
        self.send(payload)
        return self.recv()

    def read_mem(self, addr, n):
        r = self.cmd("m%x,%x" % (addr, n))
        if r.startswith("E"):
            raise IOError("read %08x failed: %s" % (addr, r))
        return bytes.fromhex(r)

    def u32(self, addr):
        return struct.unpack(">I", self.read_mem(addr, 4))[0]

    @staticmethod
    def pc_of(stop_reply):
        """PC from a 'T' stop reply (register 0x40 is the PC)."""
        m = re.search(r"(?:^|;|T[0-9a-f]{2})40:([0-9a-f]{8})", stop_reply)
        return int(m.group(1), 16) if m else None

    def set_bp(self, addr):
        return self.cmd("Z0,%x,4" % addr) == "OK"

    def clear_bp(self, addr):
        return self.cmd("z0,%x,4" % addr) == "OK"


# ------------------------------------------------------- module discovery ---
def rel_text_section(rel_path):
    """Index of the .text section in a REL's own section table."""
    d = rel_path.read_bytes()
    _id, _n, _p, nsec, sec_off = struct.unpack(">5I", d[:20])
    for i in range(nsec):
        off, ln = struct.unpack(">II", d[sec_off + 8 * i:sec_off + 8 * i + 8])
        if off & 1 and ln:
            return i
    raise ValueError("no exec section in %s" % rel_path)


def scan_modules(rsp, text_idx):
    """{module id: runtime .text base} for currently linked RELs."""
    found, node, guard = {}, rsp.u32(OS_MODULE_HEAD), 0
    while node and guard < 32:
        mod_id, nxt, _prev, nsec, sec_off = struct.unpack(">5I", rsp.read_mem(node, 20))
        idx = text_idx.get(mod_id)
        if idx is not None and idx < nsec:
            off = rsp.u32(sec_off + 8 * idx) & ~1
            if off:
                found[mod_id] = off
        node, guard = nxt, guard + 1
    return found


# ------------------------------------------------------------------- run ---
def cmd_run(a):
    wanted = a.modules.split(",")
    funcs, splits, text_idx = {}, {}, {}
    for name in wanted:
        cfg, rel, mod_id = MODULES[name]
        funcs[name] = [f for f in load_functions(cfg)]
        splits[name] = load_text_splits(cfg)
        if rel:
            text_idx[mod_id] = rel_text_section(rel)
    id_of = {n: MODULES[n][2] for n in wanted}

    rsp = Rsp(a.host, a.port)
    rsp.cmd("?")  # stub halts at boot; this returns the stop reply
    print("connected; armed modules: %s" % ", ".join(wanted))

    state = {"label": "start", "rearm": True, "quit": False, "new": None}
    hits = {}  # label -> {module: {func addr: name}}
    armed = {}  # runtime addr -> (module, static addr, name)
    bases = {}  # module -> runtime text base
    lock = threading.Lock()

    def reader():
        for line in sys.stdin:
            lab = line.strip()
            if not lab:
                continue
            with lock:
                if lab == "quit":
                    state["quit"] = True
                else:
                    state["new"] = lab
            rsp.interrupt()

    threading.Thread(target=reader, daemon=True).start()

    def arm_all():
        for addr in list(armed):
            rsp.clear_bp(addr)
        armed.clear()
        for name in wanted:
            if name == "dol":
                for fname, sec, addr in funcs[name]:
                    if rsp.set_bp(addr):
                        armed[addr] = (name, addr, fname)
            elif id_of[name] in bases:
                b = bases[name]
                for fname, sec, addr in funcs[name]:
                    if sec == ".text" and rsp.set_bp(b + addr):
                        armed[b + addr] = (name, addr, fname)
        print("armed %d breakpoints" % len(armed))

    def save():
        out = {"label_order": list(hits), "hits": {
            lab: {m: {"0x%X" % k: v for k, v in fs.items()} for m, fs in ms.items()}
            for lab, ms in hits.items()}}
        Path(a.out).write_text(json.dumps(out, indent=1))

    last_scan = 0.0
    hits[state["label"]] = {}
    rsp.send("c")
    while True:
        # wait for a stop reply, with a periodic self-interrupt to rescan RELs
        rsp.s.settimeout(a.scan_secs)
        try:
            reply = rsp.recv()
        except socket.timeout:
            rsp.interrupt()
            rsp.s.settimeout(None)
            reply = rsp.recv()
            rsp.settle()
            reason = "scan"
        else:
            rsp.s.settimeout(None)
            reason = "stop"
        pc = Rsp.pc_of(reply)
        if reason == "stop" and pc not in armed:
            rsp.settle()  # a user-typed label interrupted us, not a breakpoint
        with lock:
            newlabel, quit_ = state["new"], state["quit"]
            state["new"] = None
        if pc in armed and reason == "stop":
            mod, static, name = armed.pop(pc)
            hits[state["label"]].setdefault(mod, {})[static] = name
            rsp.clear_bp(pc)
        if quit_:
            break
        if newlabel:
            state["label"] = newlabel
            hits.setdefault(newlabel, {})
            state["rearm"] = True
            print("state -> %s" % newlabel)
        now = time.time()
        if now - last_scan > a.scan_secs or state["rearm"]:
            last_scan = now
            cur = scan_modules(rsp, text_idx)
            new_bases = {n: cur[id_of[n]] for n in wanted if id_of[n] in cur}
            if new_bases != bases:
                print("REL bases: %s" % {k: hex(v) for k, v in new_bases.items()})
                bases.clear()
                bases.update(new_bases)
                state["rearm"] = True
            if state["rearm"]:
                arm_all()
                state["rearm"] = False
            total = {m: len(v) for m, v in hits[state["label"]].items()}
            print("[%s] functions hit so far: %s" % (state["label"], total or "none yet"))
            save()
        rsp.send("c")
    save()
    print("saved %s" % a.out)
    rsp.send("D")


# ---------------------------------------------------------------- launch ---
def dolphin_ini_candidates(dolphin_exe):
    """Where Dolphin keeps Dolphin.ini, most specific first."""
    out = []
    if dolphin_exe:  # portable install: portable.txt next to the exe
        exe_dir = Path(dolphin_exe).resolve().parent
        if (exe_dir / "portable.txt").exists():
            out.append(exe_dir / "User" / "Config" / "Dolphin.ini")
    home = Path.home()
    if sys.platform == "win32":
        # Dolphin uses Documents\Dolphin Emulator when it exists, else AppData
        out.append(home / "Documents" / "Dolphin Emulator" / "Config" / "Dolphin.ini")
        appdata = os.environ.get("APPDATA")
        if appdata:
            out.append(Path(appdata) / "Dolphin Emulator" / "Config" / "Dolphin.ini")
    elif sys.platform == "darwin":
        out.append(home / "Library" / "Application Support" / "Dolphin" / "Config" / "Dolphin.ini")
    else:
        xdg = os.environ.get("XDG_CONFIG_HOME", str(home / ".config"))
        out.append(Path(xdg) / "dolphin-emu" / "Dolphin.ini")
        out.append(home / ".dolphin-emu" / "Config" / "Dolphin.ini")
    return out


def set_ini_value(ini, section, key, value):
    """Set key in [section] of an ini file; returns the previous value or None."""
    lines = ini.read_text(encoding="utf-8").splitlines() if ini.exists() else []
    key_re = re.compile(r"^\s*%s\s*=\s*(.*)$" % re.escape(key))
    cur, sec_at, old = None, None, None
    for i, line in enumerate(lines):
        s = line.strip()
        if s.startswith("[") and s.endswith("]"):
            if cur == section:
                break  # left the section without finding the key
            cur = s[1:-1]
            if cur == section:
                sec_at = i
            continue
        m = key_re.match(line) if cur == section else None
        if m:
            old = m.group(1).strip()
            lines[i] = "%s = %s" % (key, value)
            break
    if old is None:
        if sec_at is None:
            lines += ["[%s]" % section]
            sec_at = len(lines) - 1
        lines.insert(sec_at + 1, "%s = %s" % (key, value))
    ini.parent.mkdir(parents=True, exist_ok=True)
    ini.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return old


def cmd_launch(a):
    """Enable the GDB stub in Dolphin.ini, run Dolphin, then restore the ini.
    Dolphin's -C override does not turn the stub on, so the ini is edited."""
    dolphin = a.dolphin or os.environ.get("DOLPHIN_EXE")
    iso = a.iso or os.environ.get("MSSB_ISO")
    if not dolphin or not iso:
        sys.exit("need --dolphin and --iso (or DOLPHIN_EXE / MSSB_ISO env vars)")
    if a.ini:
        ini = Path(a.ini)
    else:
        cands = dolphin_ini_candidates(dolphin)
        ini = next((c for c in cands if c.exists()), None)
        if ini is None:
            sys.exit("could not find Dolphin.ini; pass --ini. Looked in:\n  "
                     + "\n  ".join(str(c) for c in cands))
    old = set_ini_value(ini, "General", "GDBPort", str(a.port))
    print("GDBPort = %d in %s" % (a.port, ini))
    try:
        subprocess.run([dolphin, "-e", iso])
    finally:
        set_ini_value(ini, "General", "GDBPort", old if old is not None else "-1")
        print("restored GDBPort in %s" % ini)


# ---------------------------------------------------------------- report ---
def cmd_report(a):
    data = json.loads(Path(a.file).read_text())
    labels = data["label_order"]
    splits = {n: load_text_splits(MODULES[n][0]) for n in MODULES}
    table = {}  # (module, file) -> label -> set(addr)
    for lab, mods in data["hits"].items():
        for mod, fs in mods.items():
            for addr in fs:
                f = file_for(splits[mod], int(addr, 16))
                table.setdefault((mod, f), {}).setdefault(lab, set()).add(addr)
    totals = {}
    for mod in MODULES:
        for _n, sec, addr in load_functions(MODULES[mod][0]):
            if sec in (".text", ".init"):
                f = file_for(splits[mod], addr)
                totals[(mod, f)] = totals.get((mod, f), 0) + 1
    print("| module | file | fns | " + " | ".join(labels) + " |")
    print("|---|---|---|" + "---|" * len(labels))
    for (mod, f) in sorted(table, key=lambda k: (k[0], k[1])):
        cells = [str(len(table[(mod, f)].get(lab, ()))) or "0" for lab in labels]
        print("| %s | %s | %d | %s |" % (mod, f, totals.get((mod, f), 0), " | ".join(cells)))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("run")
    r.add_argument("--host", default="127.0.0.1")
    r.add_argument("--port", type=int, default=2345)
    r.add_argument("--out", default="coverage.json")
    r.add_argument("--modules", default="game,menus,debug", help="comma list of: dol,game,menus,debug")
    r.add_argument("--scan-secs", type=float, default=3.0)
    r.set_defaults(fn=cmd_run)
    l = sub.add_parser("launch", help="start Dolphin with the GDB stub on, restore the ini on exit")
    l.add_argument("--dolphin", help="Dolphin executable (or env DOLPHIN_EXE); on macOS "
                   "use Dolphin.app/Contents/MacOS/Dolphin")
    l.add_argument("--iso", help="MSSB disc image (or env MSSB_ISO)")
    l.add_argument("--ini", help="Dolphin.ini path, if not in the usual user directory")
    l.add_argument("--port", type=int, default=2345)
    l.set_defaults(fn=cmd_launch)
    g = sub.add_parser("report")
    g.add_argument("file")
    g.set_defaults(fn=cmd_report)
    a = p.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()
