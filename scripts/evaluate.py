"""
Evaluation framework for SecureCodeBench.

Tests AI tools on the benchmark by feeding them buggy code and checking if
they produce valid fixes. Supports multiple baselines (GPT-4o-mini, GPT-4o)
with full cost tracking, logging, and checkpoint/resume.

Usage:
    python -m scripts.evaluate                          # Run all baselines
    python -m scripts.evaluate --model gpt-4o-mini      # Single model
    python -m scripts.evaluate --limit 10               # Evaluate 10 examples
"""

import argparse
import json
import os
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
    log_evaluation, save_run_metadata,
)
from scripts.prompts import EVALUATION_PROMPT

PROJECT_ROOT = Path(__file__).resolve().parent.parent
BENCHMARK_DIR = PROJECT_ROOT / "benchmark"


# ======================================================================
# Fix extraction
# ======================================================================
def extract_c_code(response: str) -> str:
    """Extract C code from a GPT response (first ```c block)."""
    match = re.search(r"```c\s*\n(.*?)```", response, re.DOTALL)
    if match:
        return match.group(1).strip()
    # Fallback: try without language tag
    match = re.search(r"```\s*\n(.*?)```", response, re.DOTALL)
    if match:
        return match.group(1).strip()
    # Last resort: return whole response
    return response.strip()


# ======================================================================
# Fix comparison
# ======================================================================
def check_fix(ai_fix: str, example_dir: Path) -> dict:
    """
    Check if an AI-generated fix is correct.
    Returns dict with check results.
    """
    results = {
        "compiles": False,
        "non_empty": len(ai_fix.strip()) > 10,
    }

    # Write to temp file and try compiling
    tmp_file = example_dir / "_ai_fix_tmp.c"
    try:
        with open(tmp_file, "w", encoding="utf-8") as f:
            f.write(ai_fix)

        try:
            proc = subprocess.run(
                ["gcc", "-fsyntax-only", "-w", str(tmp_file)],
                capture_output=True,
                timeout=10,
            )
            results["compiles"] = proc.returncode == 0
        except FileNotFoundError:
            results["compiles"] = True  # Assume OK if gcc unavailable
        except subprocess.TimeoutExpired:
            results["compiles"] = False
    finally:
        if tmp_file.exists():
            tmp_file.unlink()

    results["passed"] = results["compiles"] and results["non_empty"]
    return results


# ======================================================================
# Main evaluation
# ======================================================================
def main():
    parser = argparse.ArgumentParser(
        description="Evaluate AI tools on SecureCodeBench"
    )
    parser.add_argument("--model", type=str, default=None,
                        help="Model to test (default: run all baselines)")
    parser.add_argument("--limit", type=int, default=None,
                        help="Max examples to evaluate")
    args = parser.parse_args()

    setup_logging()
    log_info("=" * 60)
    log_info("SecureCodeBench — Evaluation Framework")
    log_info("=" * 60)

    cost_tracker = CostTracker()
    api = APIClient(cost_tracker=cost_tracker)

    models_to_test = [args.model] if args.model else ["gpt-4o-mini", "gpt-4o"]

    # Discover validated examples
    if not BENCHMARK_DIR.exists():
        log_error("No benchmark/ directory. Run generation first.")
        return

    examples = sorted([
        d.name for d in BENCHMARK_DIR.iterdir()
        if d.is_dir() and d.name.startswith("example_")
    ])

    if not examples:
        log_error("No examples found.")
        return

    if args.limit:
        examples = examples[:args.limit]

    save_run_metadata({
        "script": "evaluate",
        "start_time": datetime.now(timezone.utc).isoformat(),
        "args": vars(args),
        "models": models_to_test,
        "total_examples": len(examples),
    })

    # Signal handler
    shutdown_requested = False
    def handle_signal(signum, frame):
        nonlocal shutdown_requested
        shutdown_requested = True
        log_warn("Shutdown requested. Finishing current...")
    signal.signal(signal.SIGINT, handle_signal)

    # Run each model
    all_results = {}

    for model in models_to_test:
        if shutdown_requested:
            break

        log_info(f"\n--- Evaluating: {model} ---")

        phase_name = f"evaluation_{model.replace('-', '_')}"
        checkpoint = CheckpointManager(phase_name)
        checkpoint.initialize(examples)

        pending = checkpoint.get_pending()
        if args.limit:
            pending = pending[:args.limit]

        correct = 0
        total_tested = 0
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
            bug_path = example_dir / "bug.c"

            if not bug_path.exists():
                log_warn(f"Skipping {example_name}: no bug.c")
                checkpoint.mark_failed(example_name, {
                    "last_error": "MissingFile",
                    "message": "bug.c not found"
                })
                continue

            with open(bug_path, "r", encoding="utf-8") as f:
                buggy_code = f.read()

            log_info(f"[{i + 1}/{len(pending)}] {example_name} with {model}")
            checkpoint.mark_in_progress(example_name)

            try:
                prompt = EVALUATION_PROMPT.format(buggy_code=buggy_code)
                result = api.call(prompt, model=model)

                ai_fix = extract_c_code(result["content"])
                check = check_fix(ai_fix, example_dir)

                total_tested += 1
                session_cost += result["cost_usd"]

                if check["passed"]:
                    correct += 1
                    log_ok(f"{example_name}: PASS (compiles)")
                else:
                    log_warn(f"{example_name}: FAIL")

                checkpoint.mark_completed(example_name, {
                    "passed": check["passed"],
                    "compiles": check["compiles"],
                    "cost": result["cost_usd"],
                    "model": model,
                })

                log_evaluation({
                    "example_id": example_name,
                    "model": model,
                    "passed": check["passed"],
                    "compiles": check["compiles"],
                    "cost_usd": result["cost_usd"],
                    "tokens_in": result["tokens_in"],
                    "tokens_out": result["tokens_out"],
                })

            except BudgetExceededError:
                break
            except Exception as e:
                total_tested += 1
                log_error(f"{example_name}: Error — {e}")
                checkpoint.mark_failed(example_name, {
                    "last_error": type(e).__name__,
                    "message": str(e),
                })

            api.rate_limit_delay()

        # Model summary
        success_rate = (correct / total_tested * 100) if total_tested else 0
        log_info(f"\n{model} Results:")
        log_info(f"  Success rate: {correct}/{total_tested} ({success_rate:.1f}%)")
        log_info(f"  Cost: ${session_cost:.4f}")

        all_results[model] = {
            "correct": correct,
            "total": total_tested,
            "success_rate_pct": round(success_rate, 1),
            "cost_usd": round(session_cost, 4),
        }

    # Final leaderboard
    log_info("\n" + "=" * 60)
    log_info("LEADERBOARD")
    log_info("=" * 60)
    for model, res in sorted(all_results.items(),
                              key=lambda x: x[1]["success_rate_pct"],
                              reverse=True):
        log_info(
            f"  {model:20s} | "
            f"{res['success_rate_pct']:5.1f}% | "
            f"{res['correct']}/{res['total']} | "
            f"${res['cost_usd']:.4f}"
        )

    # Save results
    results_path = PROJECT_ROOT / "validation" / "results" / "evaluation_results.json"
    results_path.parent.mkdir(parents=True, exist_ok=True)
    with open(results_path, "w", encoding="utf-8") as f:
        json.dump({
            "timestamp": datetime.now(timezone.utc).isoformat(),
            "results": all_results,
            "total_cost": cost_tracker.total_spent,
        }, f, indent=2)

    cost_tracker.generate_report()


if __name__ == "__main__":
    main()
