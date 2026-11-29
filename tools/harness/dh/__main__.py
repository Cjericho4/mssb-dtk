import signal
import sys

signal.signal(signal.SIGPIPE, signal.SIG_DFL)
from .cli import main  # noqa: E402

sys.exit(main())
