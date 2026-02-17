"""
Retrofit Dafny formal specifications onto existing SecureCodeBench examples.

This is "Option B": run AFTER generating the base 500 examples to add
spec.dfy and proof.txt to each one. Full checkpoint/resume support.

Usage:
    python -m scripts.add_dafny_specs                # Process all examples
    python -m scripts.add_dafny_specs --limit 5      # Process 5 for testing
    python -m scripts.add_dafny_specs --retry         # Retry previously failed
    python -m scripts.add_dafny_specs --reverify      # Re-run Dafny on existing specs
"""

import argparse
import re
import signal
import subprocess
import sys
import time
from datetime import datetime, timezone
from pathlib import Path

import yaml

from scripts.api_client import APIClient
from scripts.checkpoint import CheckpointManager
from scripts.cost_tracker import CostTracker, BudgetExceededError
from scripts.logger import (
    setup_logging, log_info, log_ok, log_warn, log_error,
    log_generation, save_run_metadata,
)
from scripts.prompts import DAFNY_SPEC_PROMPT, DAFNY_SYSTEM_PROMPT

PROJECT_ROOT = Path(__file__).resolve().parent.parent
BENCHMARK_DIR = PROJECT_ROOT / "benchmark"


# ======================================================================
# Dafny generation & verification
# ======================================================================
def generate_dafny_for_example(api: APIClient,
                               example_dir: Path) -> dict:
    """
    Read an existing example, generate spec.dfy, verify it, save proof.txt.
    Returns result dict.
    """
    # Read existing files
    bug_code = (example_dir / "bug.c").read_text(encoding="utf-8")
    fix_code = (example_dir / "fix.c").read_text(encoding="utf-8")
    spec_text = (example_dir / "spec.txt").read_text(encoding="utf-8")

    # Read vuln type from info.yaml
    with open(example_dir / "info.yaml", "r", encoding="utf-8") as f:
        meta = yaml.safe_load(f) or {}
    vuln_type = meta.get("vulnerability_type", "unknown")

    # Generate Dafny spec via GPT
    prompt = DAFNY_SPEC_PROMPT.format(
        bug_code=bug_code,
        fix_code=fix_code,
        spec_text=spec_text,
        vuln_type=vuln_type,
    )

    result = api.call_with_fallback(
        prompt=prompt,
        system_prompt=DAFNY_SYSTEM_PROMPT,
        validate_fn=lambda c: "```" in c and len(c.strip()) > 50,
    )

    # Extract Dafny code from response
    dafny_code = _extract_dafny_code(result["content"])

    # Save spec.dfy
    with open(example_dir / "spec.dfy", "w", encoding="utf-8") as f:
        f.write(dafny_code + "\n")

    # Run Dafny verifier
    verified, proof_output = run_dafny_verify(example_dir / "spec.dfy")

    # Save proof.txt
    with open(example_dir / "proof.txt", "w", encoding="utf-8") as f:
        f.write(f"Status: {verified}\n")
        f.write(f"Model: {result['model']}\n")
        f.write(f"Timestamp: {datetime.now(timezone.utc).isoformat()}\n")
        f.write(f"\n--- Dafny Output ---\n{proof_output}\n")

    # Update info.yaml with Dafny fields
    meta["dafny_spec"] = True
    meta["dafny_verified"] = verified == "VERIFIED"
    meta["dafny_model"] = result["model"]
    meta["dafny_cost_usd"] = round(result["cost_usd"], 6)
    meta["dafny_needs_review"] = verified != "VERIFIED"

    with open(example_dir / "info.yaml", "w", encoding="utf-8") as f:
        yaml.dump(meta, f, default_flow_style=False)

    return {
        "verified": verified,
        "proof_output": proof_output,
        "model": result["model"],
        "cost": result["cost_usd"],
        "tokens_in": result["tokens_in"],
        "tokens_out": result["tokens_out"],
    }


def _extract_dafny_code(content: str) -> str:
    """Extract Dafny code block from GPT response."""
    match = re.search(r"```dafny\s*\n(.*?)```", content,
                      re.DOTALL | re.IGNORECASE)
    if match:
        return match.group(1).strip()
    match = re.search(r"```\s*\n(.*?)```", content, re.DOTALL)
    if match:
        return match.group(1).strip()
    return content.strip()


def run_dafny_verify(dfy_path: Path) -> tuple:
    """
    Run `dafny verify` on a .dfy file.
    Returns (status_str, output_str).
    """
    try:
        proc = subprocess.run(
            ["dafny", "verify", str(dfy_path)],
            capture_output=True,
            text=True,
            timeout=30,
        )
        output = proc.stdout + proc.stderr
        if proc.returncode == 0 and "0 errors" in output.lower():
            return "VERIFIED", output
        else:
            return "FAILED", output
    except FileNotFoundError:
        return "DAFNY_NOT_INSTALLED", (
            "Dafny is not installed or not on PATH.\n"
            "Install: https://github.com/dafny-lang/dafny/releases\n"
            "Spec was generated but not verified."
        )
    except subprocess.TimeoutExpired:
        return "TIMEOUT", "Dafny verification timed out (30s limit)"
    except Exception as e:
        return "ERROR", str(e)


# ======================================================================
# Main
# ======================================================================
def main():
    parser = argparse.ArgumentParser(
        description="Add Dafny formal specs to existing examples"
    )
    parser.add_argument("--limit", type=int, default=None,
                        help="Max examples to process this run")
    parser.add_argument("--retry", action="store_true",
                        help="Retry previously failed examples")
    parser.add_argument("--reverify", action="store_true",
                        help="Re-run Dafny verify on examples that have spec.dfy")
    args = parser.parse_args()

    setup_logging()
    log_info("=" * 60)
    log_info("SecureCodeBench — Dafny Formal Spec Pipeline")
    log_info("=" * 60)

    cost_tracker = CostTracker()
    checkpoint = CheckpointManager("dafny")
    api = APIClient(cost_tracker=cost_tracker)

    log_info(f"Budget: {cost_tracker.get_summary()}")

    # Discover examples
    if not BENCHMARK_DIR.exists():
        log_error("No benchmark/ directory. Run generation first.")
        return

    examples = sorted([
        d.name for d in BENCHMARK_DIR.iterdir()
        if d.is_dir() and d.name.startswith("example_")
    ])

    if not examples:
        log_error("No examples found. Run generation first.")
        return

    # Filter to examples that need Dafny specs
    if not args.reverify:
        needs_dafny = []
        for ex in examples:
            dfy_path = BENCHMARK_DIR / ex / "spec.dfy"
            if not dfy_path.exists():
                needs_dafny.append(ex)
        log_info(
            f"Found {len(examples)} examples, "
            f"{len(needs_dafny)} missing spec.dfy"
        )
        examples = needs_dafny

    checkpoint.initialize(examples)

    pending = checkpoint.get_pending()
    if args.retry:
        retryable = checkpoint.get_retryable_failures(max_attempts=5)
        if retryable:
            log_info(f"Adding {len(retryable)} retryable failures to queue")
            pending = retryable + pending

    if args.limit:
        pending = pending[:args.limit]

    log_info(f"Processing {len(pending)} examples this run")

    save_run_metadata({
        "script": "add_dafny_specs",
        "start_time": datetime.now(timezone.utc).isoformat(),
        "args": vars(args),
        "total_examples": len(examples),
        "processing_this_run": len(pending),
        "budget_at_start": cost_tracker.total_spent,
    })

    # Signal handler
    shutdown_requested = False

    def handle_signal(signum, frame):
        nonlocal shutdown_requested
        if shutdown_requested:
            checkpoint.save()
            cost_tracker.generate_report()
            sys.exit(1)
        shutdown_requested = True
        log_warn("Shutdown requested. Finishing current...")

    signal.signal(signal.SIGINT, handle_signal)

    # Stats
    generated = 0
    verified_count = 0
    failed = 0
    session_cost = 0.0

    for i, example_name in enumerate(pending):
        if shutdown_requested:
            break

        try:
            cost_tracker.check_budget()
        except BudgetExceededError as e:
            log_error(str(e))
            break

        example_dir = BENCHMARK_DIR / example_name

        # Check required source files exist
        required = ["bug.c", "fix.c", "spec.txt", "info.yaml"]
        missing = [f for f in required if not (example_dir / f).exists()]
        if missing:
            log_warn(f"Skipping {example_name}: missing {missing}")
            checkpoint.mark_failed(example_name, {
                "last_error": "MissingFiles",
                "message": f"Missing: {missing}",
            })
            continue

        log_info(
            f"[{i + 1}/{len(pending)}] {example_name}: "
            f"generating Dafny spec..."
        )
        checkpoint.mark_in_progress(example_name)

        try:
            result = generate_dafny_for_example(api, example_dir)

            generated += 1
            session_cost += result["cost"]

            if result["verified"] == "VERIFIED":
                verified_count += 1
                log_ok(
                    f"{example_name}: VERIFIED | "
                    f"Model: {result['model']} | "
                    f"Cost: ${result['cost']:.4f}"
                )
            elif result["verified"] == "DAFNY_NOT_INSTALLED":
                log_warn(
                    f"{example_name}: spec.dfy saved but Dafny not installed "
                    f"(verify manually later)"
                )
            else:
                log_warn(
                    f"{example_name}: {result['verified']} — "
                    f"flagged for review"
                )

            checkpoint.mark_completed(example_name, {
                "verified": result["verified"],
                "model": result["model"],
                "cost": result["cost"],
            })

            log_generation({
                "cve_id": example_name,
                "phase": "dafny_spec",
                "model_used": result["model"],
                "tokens_in": result["tokens_in"],
                "tokens_out": result["tokens_out"],
                "cost_usd": result["cost"],
                "status": "success",
                "dafny_verified": result["verified"],
            })

        except BudgetExceededError as e:
            log_error(str(e))
            checkpoint.mark_failed(example_name, {
                "last_error": "BudgetExceeded",
                "message": str(e),
            })
            break

        except Exception as e:
            failed += 1
            log_error(f"{example_name}: {e}")
            checkpoint.mark_failed(example_name, {
                "last_error": type(e).__name__,
                "message": str(e),
            })

        # Rate limit
        if i < len(pending) - 1 and not shutdown_requested:
            api.rate_limit_delay()

    # Summary
    log_info("=" * 60)
    log_info("Dafny Spec Run Complete")
    log_info(f"  Generated:  {generated}")
    log_info(f"  Verified:   {verified_count}")
    log_info(f"  Failed:     {failed}")
    log_info(f"  Session cost: ${session_cost:.4f}")
    log_info(f"  {cost_tracker.get_summary()}")
    log_info(f"  Progress: {checkpoint.get_progress_summary()}")
    log_info("=" * 60)

    cost_tracker.generate_report()


if __name__ == "__main__":
    main()
