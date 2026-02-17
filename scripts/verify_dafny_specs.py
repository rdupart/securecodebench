"""
Verify existing Dafny specs for SecureCodeBench examples.

This script assumes:
- benchmark/example_*/spec.dfy already exist (generated during creation)
- proof.txt may contain an earlier "DAFNY_NOT_INSTALLED" status

It will:
- Run `dafny verify` on each spec.dfy
- Overwrite proof.txt with the new verifier output
- Update info.yaml: dafny_verified, dafny_needs_review

Usage:
    python -m scripts.verify_dafny_specs                 # Verify all (pending) examples
    python -m scripts.verify_dafny_specs --limit 50      # Verify first 50
    python -m scripts.verify_dafny_specs --retry         # Re-run previously failed examples
"""

import argparse
import signal
import subprocess
import sys
from datetime import datetime, timezone
from pathlib import Path

import yaml

from scripts.checkpoint import CheckpointManager
from scripts.logger import (
    setup_logging,
    log_info,
    log_ok,
    log_warn,
    log_error,
)


PROJECT_ROOT = Path(__file__).resolve().parent.parent
BENCHMARK_DIR = PROJECT_ROOT / "benchmark"


def load_dafny_config():
    """Load Dafny settings from config/settings.yaml if present."""
    config_path = PROJECT_ROOT / "config" / "settings.yaml"
    dafny_cmd = "dafny"
    timeout_sec = 30

    if config_path.exists():
        try:
            with open(config_path, "r", encoding="utf-8") as f:
                cfg = yaml.safe_load(f) or {}
            dafny_cfg = cfg.get("dafny", {})
            dafny_cmd = dafny_cfg.get("dafny_command", dafny_cmd)
            timeout_sec = int(dafny_cfg.get("verify_timeout_sec", timeout_sec))
        except Exception:
            # Fall back to defaults if config is malformed
            pass

    return dafny_cmd, timeout_sec


def run_dafny_verify(dafny_cmd: str, dfy_path: Path, timeout_sec: int) -> tuple[str, str]:
    """
    Run `dafny verify` on a .dfy file.
    Returns (status_str, output_str).
    """
    try:
        proc = subprocess.run(
            [dafny_cmd, "verify", str(dfy_path)],
            capture_output=True,
            text=True,
            timeout=timeout_sec,
        )
        output = proc.stdout + proc.stderr
        # Match semantics used elsewhere: VERIFIED when returncode == 0 and no errors
        if proc.returncode == 0 and "0 errors" in output.lower():
            return "VERIFIED", output
        return "FAILED", output
    except FileNotFoundError:
        return "DAFNY_NOT_INSTALLED", (
            "Dafny is not installed or not on PATH.\n"
            "Install: https://github.com/dafny-lang/dafny/releases\n"
            "Spec was generated but not verified."
        )
    except subprocess.TimeoutExpired:
        return "TIMEOUT", f"Dafny verification timed out ({timeout_sec}s limit)"
    except Exception as e:
        return "ERROR", str(e)


def update_info_yaml(example_dir: Path, status: str):
    """Update dafny_* fields in info.yaml for this example."""
    yaml_path = example_dir / "info.yaml"
    if not yaml_path.exists():
        return

    try:
        with open(yaml_path, "r", encoding="utf-8") as f:
            meta = yaml.safe_load(f) or {}

        meta["dafny_spec"] = True
        meta["dafny_verified"] = status == "VERIFIED"
        meta["dafny_needs_review"] = status != "VERIFIED"

        with open(yaml_path, "w", encoding="utf-8") as f:
            yaml.dump(meta, f, default_flow_style=False)
    except Exception:
        # Don't crash verification just because of YAML update issues
        pass


def verify_example(dafny_cmd: str, timeout_sec: int, example_dir: Path) -> dict:
    """
    Verify Dafny spec for a single example.
    Returns dict with status and any error message.
    """
    dfy_path = example_dir / "spec.dfy"
    proof_path = example_dir / "proof.txt"

    if not dfy_path.exists():
        return {
            "status": "NO_SPEC",
            "message": "spec.dfy not found",
        }

    status, output = run_dafny_verify(dafny_cmd, dfy_path, timeout_sec)

    # Write proof.txt in the same format validate.py expects
    with open(proof_path, "w", encoding="utf-8") as f:
        f.write(f"Status: {status}\n")
        f.write(f"Timestamp: {datetime.now(timezone.utc).isoformat()}\n")
        f.write("\n--- Dafny Output ---\n")
        f.write(output)
        f.write("\n")

    update_info_yaml(example_dir, status)

    return {
        "status": status,
        "message": None if status == "VERIFIED" else output[:2000],
    }


def main():
    parser = argparse.ArgumentParser(
        description="Verify Dafny specs for SecureCodeBench examples"
    )
    parser.add_argument(
        "--limit",
        type=int,
        default=None,
        help="Max number of examples to verify this run",
    )
    parser.add_argument(
        "--retry",
        action="store_true",
        help="Re-run previously failed examples from the checkpoint",
    )
    args = parser.parse_args()

    setup_logging()
    log_info("=" * 60)
    log_info("SecureCodeBench — Dafny Verification Pipeline")
    log_info("=" * 60)

    if not BENCHMARK_DIR.exists():
        log_error("No benchmark/ directory found. Run generation first.")
        return

    # Discover examples
    examples = sorted(
        d.name
        for d in BENCHMARK_DIR.iterdir()
        if d.is_dir() and d.name.startswith("example_")
    )
    if not examples:
        log_error("No examples found in benchmark/.")
        return

    checkpoint = CheckpointManager("dafny_verify")
    checkpoint.initialize(examples)
    pending = checkpoint.get_pending()

    if args.retry:
        retryable = checkpoint.get_retryable_failures(max_attempts=99)
        if retryable:
            log_info(f"Adding {len(retryable)} previously failed examples back to queue")
            pending = retryable + pending

    if args.limit:
        pending = pending[: args.limit]

    log_info(f"Verifying Dafny specs for {len(pending)} examples")

    dafny_cmd, timeout_sec = load_dafny_config()
    log_info(f"Using Dafny command: {dafny_cmd} (timeout: {timeout_sec}s)")

    # Signal handler for graceful shutdown
    shutdown_requested = False

    def handle_signal(signum, frame):
        nonlocal shutdown_requested
        shutdown_requested = True
        log_warn("Shutdown requested. Finishing current example...")

    signal.signal(signal.SIGINT, handle_signal)

    verified = 0
    failed = 0
    skipped = 0

    for idx, example_name in enumerate(pending):
        if shutdown_requested:
            break

        example_dir = BENCHMARK_DIR / example_name
        log_info(f"[{idx + 1}/{len(pending)}] {example_name}: verifying Dafny spec")
        checkpoint.mark_in_progress(example_name)

        try:
            result = verify_example(dafny_cmd, timeout_sec, example_dir)
            status = result["status"]

            if status == "NO_SPEC":
                skipped += 1
                log_warn(f"{example_name}: no spec.dfy, skipping")
                checkpoint.mark_completed(example_name, {"status": "NO_SPEC"})
            elif status == "VERIFIED":
                verified += 1
                log_ok(f"{example_name}: VERIFIED")
                checkpoint.mark_completed(example_name, {"status": "VERIFIED"})
            elif status == "DAFNY_NOT_INSTALLED":
                failed += 1
                log_warn(
                    f"{example_name}: Dafny not installed or not on PATH "
                    f"(status: {status})"
                )
                checkpoint.mark_failed(
                    example_name,
                    {
                        "last_error": "DAFNY_NOT_INSTALLED",
                        "message": result.get("message"),
                    },
                )
            else:
                failed += 1
                log_warn(f"{example_name}: verification status {status}")
                checkpoint.mark_failed(
                    example_name,
                    {
                        "last_error": status,
                        "message": result.get("message"),
                    },
                )
        except Exception as e:
            failed += 1
            log_error(f"{example_name}: exception during verification — {e}")
            checkpoint.mark_failed(
                example_name,
                {
                    "last_error": type(e).__name__,
                    "message": str(e),
                },
            )

    total_checked = verified + failed + skipped
    log_info("=" * 60)
    log_info("Dafny Verification Run Complete")
    log_info(f"  Verified: {verified}")
    log_info(f"  Failed:   {failed}")
    log_info(f"  Skipped:  {skipped}")
    log_info(f"  Total:    {total_checked}")
    log_info(f"  Progress: {checkpoint.get_progress_summary()}")
    log_info("=" * 60)


if __name__ == "__main__":
    main()

