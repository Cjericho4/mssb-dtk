"""objdump for decomp-permuter: powerpc-eabi-objdump with literal-pool labels normalised.

The target's pool labels (lbl_3_rodata_12C8) and MWCC's (@2046) never agree, so
both become LIT; every other symbol name is left as is. setup.py points each
permuter directory's settings.toml at this script.
"""
import re
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
OBJDUMP = REPO / "build" / "binutils" / "powerpc-eabi-objdump.exe"
if not OBJDUMP.exists():
    OBJDUMP = OBJDUMP.with_suffix("")

out = subprocess.check_output([str(OBJDUMP), "-dr", "-EB", "-mpowerpc", "-M", "broadway"] + sys.argv[1:])
text = re.sub(r"(?<![\w.])(@\d+|lbl_\w+)", "LIT", out.decode("utf-8", "replace"))
try:
    sys.stdout.write(text)
except OSError:
    sys.exit(1)  # the permuter stopped reading
