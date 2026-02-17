"""
Centralized logging for SecureCodeBench.

Every script imports this module. Provides:
  - Live timestamped console output (with colors)
  - File logging to per-run directories
  - Structured JSONL append logging for generation/validation/evaluation/api calls
  - Error logging with full tracebacks
"""

import json
import logging
import os
import sys
import traceback
from datetime import datetime, timezone
from pathlib import Path

try:
    from colorama import Fore, Style, init as colorama_init
    colorama_init()
    HAS_COLOR = True
except ImportError:
    HAS_COLOR = False


# ---------------------------------------------------------------------------
# Paths
# ---------------------------------------------------------------------------
PROJECT_ROOT = Path(__file__).resolve().parent.parent
LOGS_DIR = PROJECT_ROOT / "logs"
RUN_HISTORY_DIR = LOGS_DIR / "run_history"

# JSONL log files
GENERATION_LOG = LOGS_DIR / "generation_log.jsonl"
VALIDATION_LOG = LOGS_DIR / "validation_log.jsonl"
EVALUATION_LOG = LOGS_DIR / "evaluation_log.jsonl"
API_CALLS_LOG = LOGS_DIR / "api_calls.jsonl"
ERRORS_LOG = LOGS_DIR / "errors.log"


# ---------------------------------------------------------------------------
# Colored formatter for console
# ---------------------------------------------------------------------------
class ColoredFormatter(logging.Formatter):
    LEVEL_COLORS = {
        "DEBUG": Fore.CYAN if HAS_COLOR else "",
        "INFO": Fore.GREEN if HAS_COLOR else "",
        "WARNING": Fore.YELLOW if HAS_COLOR else "",
        "ERROR": Fore.RED if HAS_COLOR else "",
        "CRITICAL": Fore.RED + Style.BRIGHT if HAS_COLOR else "",
    }
    RESET = Style.RESET_ALL if HAS_COLOR else ""

    def format(self, record):
        ts = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        color = self.LEVEL_COLORS.get(record.levelname, "")
        tag = record.levelname
        # Custom tags for our domain
        if hasattr(record, "tag"):
            tag = record.tag
        msg = record.getMessage()
        return f"{color}[{ts}] [{tag}]{self.RESET} {msg}"


class PlainFormatter(logging.Formatter):
    def format(self, record):
        ts = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        tag = record.levelname
        if hasattr(record, "tag"):
            tag = record.tag
        return f"[{ts}] [{tag}] {record.getMessage()}"


# ---------------------------------------------------------------------------
# Global state
# ---------------------------------------------------------------------------
_logger = None
_run_dir = None


def setup_logging(run_name: str = None) -> logging.Logger:
    """
    Initialize logging for a run.
    Call once at the start of each script.
    Returns the configured logger.
    """
    global _logger, _run_dir

    if _logger is not None:
        return _logger

    # Ensure directories exist
    LOGS_DIR.mkdir(parents=True, exist_ok=True)
    RUN_HISTORY_DIR.mkdir(parents=True, exist_ok=True)

    # Create run directory
    if run_name is None:
        run_name = f"run_{datetime.now().strftime('%Y%m%d_%H%M%S')}"
    _run_dir = RUN_HISTORY_DIR / run_name
    _run_dir.mkdir(parents=True, exist_ok=True)

    # Create logger
    _logger = logging.getLogger("securecode")
    _logger.setLevel(logging.DEBUG)
    _logger.handlers.clear()

    # Console handler (INFO level, colored)
    console_handler = logging.StreamHandler(sys.stdout)
    console_handler.setLevel(logging.INFO)
    console_handler.setFormatter(ColoredFormatter())
    _logger.addHandler(console_handler)

    # File handler -> run-specific console_output.txt (DEBUG level)
    file_handler = logging.FileHandler(
        _run_dir / "console_output.txt", encoding="utf-8"
    )
    file_handler.setLevel(logging.DEBUG)
    file_handler.setFormatter(PlainFormatter())
    _logger.addHandler(file_handler)

    # Error handler -> errors.log (ERROR level)
    error_handler = logging.FileHandler(ERRORS_LOG, encoding="utf-8")
    error_handler.setLevel(logging.ERROR)
    error_handler.setFormatter(PlainFormatter())
    _logger.addHandler(error_handler)

    return _logger


def get_logger() -> logging.Logger:
    """Get the global logger, initializing if needed."""
    global _logger
    if _logger is None:
        setup_logging()
    return _logger


def get_run_dir() -> Path:
    """Get the current run's log directory."""
    global _run_dir
    if _run_dir is None:
        setup_logging()
    return _run_dir


# ---------------------------------------------------------------------------
# Convenience log functions with custom tags
# ---------------------------------------------------------------------------
def log_info(msg: str):
    get_logger().info(msg, extra={"tag": "INFO"})

def log_ok(msg: str):
    get_logger().info(msg, extra={"tag": "OK"})

def log_api(msg: str):
    get_logger().info(msg, extra={"tag": "API"})

def log_cost(msg: str):
    get_logger().info(msg, extra={"tag": "COST"})

def log_warn(msg: str):
    get_logger().warning(msg, extra={"tag": "WARN"})

def log_error(msg: str):
    get_logger().error(msg, extra={"tag": "ERROR"})

def log_debug(msg: str):
    get_logger().debug(msg, extra={"tag": "DEBUG"})


# ---------------------------------------------------------------------------
# Structured JSONL logging
# ---------------------------------------------------------------------------
def _append_jsonl(filepath: Path, data: dict):
    """Append one JSON line to a JSONL file. Crash-safe (one line at a time)."""
    filepath.parent.mkdir(parents=True, exist_ok=True)
    with open(filepath, "a", encoding="utf-8") as f:
        f.write(json.dumps(data, default=str) + "\n")


def log_generation(data: dict):
    """Log a generation attempt to generation_log.jsonl."""
    data.setdefault("timestamp", datetime.now(timezone.utc).isoformat())
    _append_jsonl(GENERATION_LOG, data)


def log_validation(data: dict):
    """Log a validation result to validation_log.jsonl."""
    data.setdefault("timestamp", datetime.now(timezone.utc).isoformat())
    _append_jsonl(VALIDATION_LOG, data)


def log_evaluation(data: dict):
    """Log an evaluation result to evaluation_log.jsonl."""
    data.setdefault("timestamp", datetime.now(timezone.utc).isoformat())
    _append_jsonl(EVALUATION_LOG, data)


def log_api_call(data: dict):
    """Log a raw API call to api_calls.jsonl."""
    data.setdefault("timestamp", datetime.now(timezone.utc).isoformat())
    _append_jsonl(API_CALLS_LOG, data)


def log_error_detail(cve_id: str, phase: str, attempt: int, model: str,
                     error_type: str, message: str):
    """Log a detailed error to errors.log with traceback."""
    tb = traceback.format_exc()
    entry = (
        f"\n{'=' * 50}\n"
        f"ERROR {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}\n"
        f"CVE: {cve_id}\n"
        f"Phase: {phase}\n"
        f"Attempt: {attempt}\n"
        f"Model: {model}\n"
        f"Error Type: {error_type}\n"
        f"Message: {message}\n"
        f"Traceback:\n{tb}\n"
        f"{'=' * 50}\n"
    )
    ERRORS_LOG.parent.mkdir(parents=True, exist_ok=True)
    with open(ERRORS_LOG, "a", encoding="utf-8") as f:
        f.write(entry)


# ---------------------------------------------------------------------------
# Run metadata
# ---------------------------------------------------------------------------
def save_run_metadata(metadata: dict):
    """Save metadata for the current run (start time, args, etc.)."""
    run_dir = get_run_dir()
    path = run_dir / "run_metadata.json"
    with open(path, "w", encoding="utf-8") as f:
        json.dump(metadata, f, indent=2, default=str)
