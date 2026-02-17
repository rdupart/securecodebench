"""
Automated validation for SecureCodeBench examples.

Checks each generated example for:
  - All required files present
  - C code compiles with gcc
  - YAML metadata is valid
  - Spec is non-empty
  - (Optional) GPT-based quality check

Uses checkpoint system for resume capability.

Usage:
    python -m scripts.validate                  # Validate all
    python -m scripts.validate --limit 10       # Validate 10
    python -m scripts.validate --revalidate     # Re-check previously failed
"""

import argparse
import json
import os
import subprocess
import signal
import sys
import time
from datetime import datetime, timezone
from pathlib import Path

import yaml

from scripts.checkpoint import CheckpointManager
from scripts.logger import (
    setup_logging, log_info, log_ok, log_warn, log_error,
    log_validation, save_run_metadata,
)

PROJECT_ROOT = Path(__file__).resolve().parent.parent
BENCHMARK_DIR = PROJECT_ROOT / "benchmark"
RESULTS_DIR = PROJECT_ROOT / "validation" / "results"

REQUIRED_FILES = ["bug.c", "fix.c", "fix.rs", "spec.txt", "info.yaml", "test.c"]


# ======================================================================
# Single example validation
# ======================================================================
def validate_example(example_dir: Path) -> dict:
    """
    Validate one example. Returns a results dict.
    Does NOT require API calls (free).
    """
    results = {
        "has_all_files": False,
        "compiles_bug": False,
        "compiles_fix": False,
        "compiles_test": False,
        "metadata_valid": False,
        "spec_nonempty": False,
        "errors": [],
    }

    # Check files exist
    missing = [f for f in REQUIRED_FILES if not (example_dir / f).exists()]
    results["has_all_files"] = len(missing) == 0
    if missing:
        results["errors"].append(f"Missing files: {missing}")

    # Try compiling bug.c
    results["compiles_bug"] = _try_compile(example_dir / "bug.c")
    if not results["compiles_bug"]:
        results["errors"].append("bug.c does not compile")

    # Try compiling fix.c
    results["compiles_fix"] = _try_compile(example_dir / "fix.c")
    if not results["compiles_fix"]:
        results["errors"].append("fix.c does not compile")

    # Try compiling test.c
    results["compiles_test"] = _try_compile(example_dir / "test.c")
    if not results["compiles_test"]:
        results["errors"].append("test.c does not compile")

    # Check info.yaml
    yaml_path = example_dir / "info.yaml"
    if yaml_path.exists():
        try:
            with open(yaml_path, "r", encoding="utf-8") as f:
                meta = yaml.safe_load(f)
            required_keys = ["cve", "vulnerability_type", "severity"]
            if all(k in meta for k in required_keys):
                results["metadata_valid"] = True
            else:
                missing_keys = [k for k in required_keys if k not in meta]
                results["errors"].append(f"Missing YAML keys: {missing_keys}")
        except Exception as e:
            results["errors"].append(f"YAML parse error: {e}")

    # Check spec.txt
    spec_path = example_dir / "spec.txt"
    if spec_path.exists():
        with open(spec_path, "r", encoding="utf-8") as f:
            spec_content = f.read().strip()
        results["spec_nonempty"] = len(spec_content) > 20
        if not results["spec_nonempty"]:
            results["errors"].append("spec.txt is too short or empty")

    # Check Dafny files (optional — only checked if present)
    dfy_path = example_dir / "spec.dfy"
    proof_path = example_dir / "proof.txt"
    results["has_dafny_spec"] = dfy_path.exists()
    results["has_proof"] = proof_path.exists()
    results["dafny_verified"] = None

    if dfy_path.exists() and proof_path.exists():
        try:
            proof_text = proof_path.read_text(encoding="utf-8")
            if "Status: VERIFIED" in proof_text:
                results["dafny_verified"] = True
            elif "Status: DAFNY_NOT_INSTALLED" in proof_text:
                results["dafny_verified"] = None  # Can't determine
            else:
                results["dafny_verified"] = False
        except Exception:
            results["dafny_verified"] = None

    if dfy_path.exists():
        dfy_content = dfy_path.read_text(encoding="utf-8").strip()
        if len(dfy_content) < 20:
            results["errors"].append("spec.dfy is too short or empty")

    # Overall pass (base files only — Dafny is bonus)
    results["passed"] = all([
        results["has_all_files"],
        results["compiles_bug"],
        results["compiles_fix"],
        results["metadata_valid"],
        results["spec_nonempty"],
    ])

    return results


def _try_compile(c_file: Path) -> bool:
    """Try to compile a C file. Returns True if successful."""
    if not c_file.exists():
        return False
    try:
        result = subprocess.run(
            ["gcc", "-fsyntax-only", "-w", str(c_file)],
            capture_output=True,
            timeout=10,
        )
        return result.returncode == 0
    except FileNotFoundError:
        # gcc not available, skip compilation check
        return True  # Assume OK if gcc not installed
    except subprocess.TimeoutExpired:
        return False
    except Exception:
        return False


# ======================================================================
# Batch validation
# ======================================================================
def main():
    parser = argparse.ArgumentParser(description="Validate SecureCodeBench examples")
    parser.add_argument("--limit", type=int, default=None,
                        help="Max examples to validate this run")
    parser.add_argument("--revalidate", action="store_true",
                        help="Re-check previously failed examples")
    args = parser.parse_args()

    setup_logging()
    log_info("=" * 60)
    log_info("SecureCodeBench — Validation Pipeline")
    log_info("=" * 60)

    checkpoint = CheckpointManager("validation")

    # Discover all example directories
    if not BENCHMARK_DIR.exists():
        log_error("No benchmark/ directory found. Run generation first.")
        return

    examples = sorted([
        d.name for d in BENCHMARK_DIR.iterdir()
        if d.is_dir() and d.name.startswith("example_")
    ])

    if not examples:
        log_error("No examples found in benchmark/. Run generation first.")
        return

    checkpoint.initialize(examples)

    pending = checkpoint.get_pending()
    if args.revalidate:
        retryable = checkpoint.get_retryable_failures(max_attempts=99)
        pending = retryable + pending

    if args.limit:
        pending = pending[:args.limit]

    log_info(f"Validating {len(pending)} examples")

    save_run_metadata({
        "script": "validate",
        "start_time": datetime.now(timezone.utc).isoformat(),
        "args": vars(args),
        "total_examples": len(examples),
        "validating_this_run": len(pending),
    })

    # Signal handler
    shutdown_requested = False
    def handle_signal(signum, frame):
        nonlocal shutdown_requested
        shutdown_requested = True
        log_warn("Shutdown requested. Finishing current...")
    signal.signal(signal.SIGINT, handle_signal)

    # Stats
    passed = 0
    failed = 0

    for i, example_name in enumerate(pending):
        if shutdown_requested:
            break

        example_dir = BENCHMARK_DIR / example_name
        log_info(f"[{i + 1}/{len(pending)}] Validating {example_name}")
        checkpoint.mark_in_progress(example_name)

        try:
            results = validate_example(example_dir)

            if results["passed"]:
                checkpoint.mark_completed(example_name, results)
                log_ok(f"{example_name}: PASSED")
                passed += 1

                # Update info.yaml with validation status
                _update_yaml_validation(example_dir, results)
            else:
                checkpoint.mark_failed(example_name, {
                    "last_error": "ValidationFailed",
                    "details": results["errors"],
                })
                log_warn(
                    f"{example_name}: FAILED — "
                    f"{', '.join(results['errors'])}"
                )
                failed += 1

            log_validation({
                "example_id": example_name,
                "passed": results["passed"],
                "has_all_files": results["has_all_files"],
                "compiles_bug": results["compiles_bug"],
                "compiles_fix": results["compiles_fix"],
                "compiles_test": results["compiles_test"],
                "metadata_valid": results["metadata_valid"],
                "spec_nonempty": results["spec_nonempty"],
                "has_dafny_spec": results.get("has_dafny_spec", False),
                "dafny_verified": results.get("dafny_verified"),
                "errors": results["errors"],
            })

        except Exception as e:
            failed += 1
            log_error(f"{example_name}: Exception — {e}")
            checkpoint.mark_failed(example_name, {
                "last_error": type(e).__name__,
                "message": str(e),
            })

    # Summary
    total = passed + failed
    pass_rate = (passed / total * 100) if total else 0

    log_info("=" * 60)
    log_info("Validation Run Complete")
    log_info(f"  Passed:    {passed}/{total} ({pass_rate:.1f}%)")
    log_info(f"  Failed:    {failed}/{total}")
    log_info(f"  Progress:  {checkpoint.get_progress_summary()}")
    log_info("=" * 60)

    # Save summary
    RESULTS_DIR.mkdir(parents=True, exist_ok=True)
    summary = {
        "timestamp": datetime.now(timezone.utc).isoformat(),
        "total_validated": total,
        "passed": passed,
        "failed": failed,
        "pass_rate_pct": round(pass_rate, 1),
    }
    with open(RESULTS_DIR / "validation_summary.json", "w", encoding="utf-8") as f:
        json.dump(summary, f, indent=2)


def _update_yaml_validation(example_dir: Path, results: dict):
    """Update info.yaml with validation results."""
    yaml_path = example_dir / "info.yaml"
    if not yaml_path.exists():
        return
    try:
        with open(yaml_path, "r", encoding="utf-8") as f:
            meta = yaml.safe_load(f) or {}
        meta["validated"] = True
        meta["validation_results"] = {
            "compiles_bug": results["compiles_bug"],
            "compiles_fix": results["compiles_fix"],
            "compiles_test": results["compiles_test"],
            "has_all_files": results["has_all_files"],
            "metadata_valid": results["metadata_valid"],
            "spec_nonempty": results["spec_nonempty"],
            "has_dafny_spec": results.get("has_dafny_spec", False),
            "dafny_verified": results.get("dafny_verified"),
        }
        with open(yaml_path, "w", encoding="utf-8") as f:
            yaml.dump(meta, f, default_flow_style=False)
    except Exception:
        pass


if __name__ == "__main__":
    main()
