"""
Fix failing Dafny specs using GPT.

Reads each example's spec.dfy + Dafny error output from proof.txt,
sends both to GPT to produce a corrected spec, re-verifies, and updates
proof.txt + info.yaml.

Full checkpoint/resume support. Uses the same budget/cost tracking as
the rest of the pipeline.

Usage:
    python -m scripts.fix_dafny_specs                # Fix all failing specs
    python -m scripts.fix_dafny_specs --limit 20     # Fix first 20
    python -m scripts.fix_dafny_specs --max-attempts 3  # Up to 3 GPT fix rounds per spec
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
from scripts.prompts import DAFNY_FIX_PROMPT, DAFNY_SYSTEM_PROMPT

PROJECT_ROOT = Path(__file__).resolve().parent.parent
BENCHMARK_DIR = PROJECT_ROOT / "benchmark"


def load_dafny_config():
    """Load Dafny settings from config/settings.yaml."""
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
            pass

    return dafny_cmd, timeout_sec


def run_dafny_verify(dafny_cmd: str, dfy_path: Path, timeout_sec: int):
    """Run `dafny verify` on a .dfy file. Returns (status_str, output_str)."""
    try:
        proc = subprocess.run(
            [dafny_cmd, "verify", str(dfy_path)],
            capture_output=True, text=True, timeout=timeout_sec,
        )
        output = proc.stdout + proc.stderr
        if proc.returncode == 0 and "0 errors" in output.lower():
            return "VERIFIED", output
        return "FAILED", output
    except FileNotFoundError:
        return "DAFNY_NOT_INSTALLED", "Dafny is not installed or not on PATH."
    except subprocess.TimeoutExpired:
        return "TIMEOUT", f"Dafny verification timed out ({timeout_sec}s limit)"
    except Exception as e:
        return "ERROR", str(e)


def extract_dafny_code(content: str) -> str:
    """Extract Dafny code block from GPT response."""
    match = re.search(r"```dafny\s*\n(.*?)```", content,
                      re.DOTALL | re.IGNORECASE)
    if match:
        return match.group(1).strip()
    match = re.search(r"```\s*\n(.*?)```", content, re.DOTALL)
    if match:
        return match.group(1).strip()
    return content.strip()


def find_failing_examples():
    """Find examples where spec.dfy exists but dafny_verified is False."""
    failing = []
    if not BENCHMARK_DIR.exists():
        return failing

    for d in sorted(BENCHMARK_DIR.iterdir()):
        if not d.is_dir() or not d.name.startswith("example_"):
            continue

        dfy_path = d / "spec.dfy"
        yaml_path = d / "info.yaml"

        if not dfy_path.exists() or not yaml_path.exists():
            continue

        try:
            with open(yaml_path, "r", encoding="utf-8") as f:
                meta = yaml.safe_load(f) or {}
            if not meta.get("dafny_verified", False):
                failing.append(d.name)
        except Exception:
            failing.append(d.name)

    return failing


def get_dafny_error(example_dir: Path) -> str:
    """Read the Dafny error from proof.txt."""
    proof_path = example_dir / "proof.txt"
    if not proof_path.exists():
        return "No proof.txt found — spec has not been verified yet."

    text = proof_path.read_text(encoding="utf-8")
    marker = "--- Dafny Output ---"
    idx = text.find(marker)
    if idx >= 0:
        return text[idx + len(marker):].strip()
    return text.strip()


MODEL_CASCADE = ["gpt-4o-mini", "gpt-4o", "o3-mini", "o1", "gpt-5.2"]


def fix_single_example(api: APIClient, dafny_cmd: str, timeout_sec: int,
                       example_dir: Path, cascade: list) -> dict:
    """
    Attempt to fix a single example's Dafny spec using a model cascade.
    Starts with the first model and escalates to the next on failure.
    """
    spec_text = (example_dir / "spec.txt").read_text(encoding="utf-8")
    current_dfy = (example_dir / "spec.dfy").read_text(encoding="utf-8")

    total_cost = 0.0
    total_tokens_in = 0
    total_tokens_out = 0
    last_model = "unknown"

    models_to_try = cascade

    for attempt, model in enumerate(models_to_try, 1):
        dafny_error = get_dafny_error(example_dir)

        prompt = DAFNY_FIX_PROMPT.format(
            spec_text=spec_text[:500],
            dafny_spec=current_dfy[:2000],
            dafny_error=dafny_error[:2000],
        )

        log_info(f"  Attempt {attempt}/{len(models_to_try)}: {model}")

        result = api.call(
            prompt=prompt,
            model=model,
            system_prompt=DAFNY_SYSTEM_PROMPT,
        )

        total_cost += result["cost_usd"]
        total_tokens_in += result["tokens_in"]
        total_tokens_out += result["tokens_out"]
        last_model = result["model"]

        new_dfy = extract_dafny_code(result["content"])

        with open(example_dir / "spec.dfy", "w", encoding="utf-8") as f:
            f.write(new_dfy + "\n")

        status, output = run_dafny_verify(
            dafny_cmd, example_dir / "spec.dfy", timeout_sec
        )

        with open(example_dir / "proof.txt", "w", encoding="utf-8") as f:
            f.write(f"Status: {status}\n")
            f.write(f"Fix attempt: {attempt}/{len(models_to_try)} ({model})\n")
            f.write(f"Model: {model}\n")
            f.write(f"Timestamp: {datetime.now(timezone.utc).isoformat()}\n")
            f.write(f"\n--- Dafny Output ---\n{output}\n")

        if status == "VERIFIED":
            _update_info_yaml(example_dir, True, total_cost, model)
            return {
                "status": "VERIFIED",
                "attempts": attempt,
                "cost": total_cost,
                "tokens_in": total_tokens_in,
                "tokens_out": total_tokens_out,
                "model": model,
            }

        current_dfy = new_dfy

    _update_info_yaml(example_dir, False, total_cost, last_model)
    return {
        "status": "FAILED",
        "attempts": len(models_to_try),
        "cost": total_cost,
        "tokens_in": total_tokens_in,
        "tokens_out": total_tokens_out,
        "model": last_model,
    }


def _update_info_yaml(example_dir: Path, verified: bool,
                      fix_cost: float, model: str):
    """Update info.yaml with Dafny fix results."""
    yaml_path = example_dir / "info.yaml"
    if not yaml_path.exists():
        return
    try:
        with open(yaml_path, "r", encoding="utf-8") as f:
            meta = yaml.safe_load(f) or {}
        meta["dafny_verified"] = verified
        meta["dafny_needs_review"] = not verified
        meta["dafny_fix_cost_usd"] = round(fix_cost, 6)
        meta["dafny_fix_model"] = model
        with open(yaml_path, "w", encoding="utf-8") as f:
            yaml.dump(meta, f, default_flow_style=False)
    except Exception:
        pass


def main():
    parser = argparse.ArgumentParser(
        description="Fix failing Dafny specs using GPT"
    )
    parser.add_argument("--limit", type=int, default=None,
                        help="Max examples to fix this run")
    parser.add_argument("--max-attempts", type=int, default=5,
                        help="Max GPT fix rounds per spec (default: 5, cascade ends at gpt-5.2)")
    parser.add_argument("--cascade", type=str, default=None,
                        help="Override cascade: comma-separated model names, e.g. o3,gpt-5.2")
    args = parser.parse_args()

    setup_logging()
    log_info("=" * 60)
    log_info("SecureCodeBench — Dafny Spec Fix Pipeline")
    log_info("=" * 60)

    cost_tracker = CostTracker()
    cascade = MODEL_CASCADE[: args.max_attempts]
    if args.cascade:
        cascade = [m.strip() for m in args.cascade.split(",") if m.strip()]
        # Use a separate checkpoint so the 87 "already completed but still failing"
        # get processed instead of being skipped by the main run's checkpoint
        checkpoint_name = "dafny_fix_" + "_".join(cascade)
    else:
        checkpoint_name = "dafny_fix"
    checkpoint = CheckpointManager(checkpoint_name)
    api = APIClient(cost_tracker=cost_tracker)
    dafny_cmd, timeout_sec = load_dafny_config()

    log_info(f"Budget: {cost_tracker.get_summary()}")
    log_info(f"Dafny: {dafny_cmd} (timeout: {timeout_sec}s)")
    if args.cascade:
        log_info(f"Cascade (override): {' -> '.join(cascade)}")
    else:
        log_info(f"Max fix attempts per spec: {len(cascade)}")

    # Find all examples with failing Dafny specs
    failing = find_failing_examples()
    if not failing:
        log_info("No failing Dafny specs found. Nothing to fix.")
        return

    log_info(f"Found {len(failing)} examples with failing Dafny specs")

    checkpoint.initialize(failing)
    pending = checkpoint.get_pending()

    if args.limit:
        pending = pending[:args.limit]

    log_info(f"Processing {len(pending)} examples this run")

    save_run_metadata({
        "script": "fix_dafny_specs",
        "start_time": datetime.now(timezone.utc).isoformat(),
        "args": vars(args),
        "total_failing": len(failing),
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

    fixed = 0
    still_failing = 0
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
        log_info(f"[{i + 1}/{len(pending)}] {example_name}: fixing Dafny spec...")
        checkpoint.mark_in_progress(example_name)

        try:
            result = fix_single_example(
                api, dafny_cmd, timeout_sec,
                example_dir, cascade,
            )

            session_cost += result["cost"]

            if result["status"] == "VERIFIED":
                fixed += 1
                log_ok(
                    f"{example_name}: VERIFIED after {result['attempts']} "
                    f"attempt(s) | Cost: ${result['cost']:.4f}"
                )
                checkpoint.mark_completed(example_name, {
                    "status": "VERIFIED",
                    "attempts": result["attempts"],
                    "cost": result["cost"],
                })
            else:
                still_failing += 1
                log_warn(
                    f"{example_name}: still FAILED after "
                    f"{result['attempts']} attempt(s) | "
                    f"Cost: ${result['cost']:.4f}"
                )
                checkpoint.mark_completed(example_name, {
                    "status": "FAILED",
                    "attempts": result["attempts"],
                    "cost": result["cost"],
                })

            log_generation({
                "cve_id": example_name,
                "phase": "dafny_fix",
                "model_used": result["model"],
                "tokens_in": result["tokens_in"],
                "tokens_out": result["tokens_out"],
                "cost_usd": result["cost"],
                "status": result["status"],
                "attempts": result["attempts"],
            })

        except BudgetExceededError as e:
            log_error(str(e))
            checkpoint.mark_failed(example_name, {
                "last_error": "BudgetExceeded",
                "message": str(e),
            })
            break

        except Exception as e:
            still_failing += 1
            log_error(f"{example_name}: {e}")
            checkpoint.mark_failed(example_name, {
                "last_error": type(e).__name__,
                "message": str(e),
            })

        # Rate limit
        if i < len(pending) - 1 and not shutdown_requested:
            api.rate_limit_delay()

    # Summary
    total = fixed + still_failing
    fix_rate = (fixed / total * 100) if total else 0

    log_info("=" * 60)
    log_info("Dafny Fix Run Complete")
    log_info(f"  Fixed (VERIFIED):  {fixed}/{total} ({fix_rate:.1f}%)")
    log_info(f"  Still failing:     {still_failing}/{total}")
    log_info(f"  Session cost:      ${session_cost:.4f}")
    log_info(f"  {cost_tracker.get_summary()}")
    log_info(f"  Progress: {checkpoint.get_progress_summary()}")
    log_info("=" * 60)

    cost_tracker.generate_report()


if __name__ == "__main__":
    main()
