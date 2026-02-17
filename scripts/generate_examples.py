"""
Main generation pipeline for SecureCodeBench.

Workflow:
  1. Read CVE IDs from data/cve_list.txt
  2. For each CVE: fetch REAL data from NVD API + actual patch from GitHub
  3. Feed real code to GPT to clean/format + generate Rust, spec, Dafny, test
  4. Save to benchmark/example_NNN/ with full tracking
  5. Dafny is always generated inline (Option A)

The core vulnerability code comes from REAL patches — GPT only formats it.

Usage:
    python -m scripts.generate_examples              # Process all pending CVEs
    python -m scripts.generate_examples --limit 5    # Process only 5
    python -m scripts.generate_examples --retry       # Retry failed CVEs
    python -m scripts.generate_examples --no-dafny    # Skip Dafny generation
"""

import argparse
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
from scripts.cve_fetcher import CVEFetcher
from scripts.logger import (
    setup_logging, log_info, log_ok, log_warn, log_error,
    log_generation, log_error_detail, save_run_metadata,
)
from scripts.prompts import (
    SYSTEM_PROMPT, FULL_EXAMPLE_PROMPT, DESCRIPTION_ONLY_PROMPT,
)

PROJECT_ROOT = Path(__file__).resolve().parent.parent
BENCHMARK_DIR = PROJECT_ROOT / "benchmark"
DATA_DIR = PROJECT_ROOT / "data"
CVE_LIST_PATH = DATA_DIR / "cve_list.txt"


# ======================================================================
# Response parser
# ======================================================================
def parse_gpt_response(content: str) -> dict:
    """
    Parse GPT response into individual files.
    Handles 8-section format (with Dafny) and 7-section format (without).

    Returns dict with keys:
        bug_c, fix_c, fix_rs, spec, vuln_type, severity, test_c
        + optionally: dafny_spec
    """
    result = {}

    def extract_code(header_pattern: str, lang: str) -> str:
        pattern = (
            header_pattern + r".*?"
            r"```" + lang + r"\s*\n(.*?)```"
        )
        match = re.search(pattern, content, re.DOTALL | re.IGNORECASE)
        if not match:
            raise ValueError(
                f"Missing code block: {header_pattern} (```{lang}```)"
            )
        return match.group(1).strip()

    result["bug_c"] = extract_code(r"###?\s*1\.?\s*VULNERABLE CODE", "c")
    result["fix_c"] = extract_code(r"###?\s*2\.?\s*FIXED CODE\s*\(C\)", "c")
    result["fix_rs"] = extract_code(r"###?\s*3\.?\s*FIXED CODE\s*\(RUST\)", "rust")
    result["test_c"] = extract_code(r"###?\s*7\.?\s*TEST CASE", "c")

    # Extract specification (plain text after header 4)
    spec_match = re.search(
        r"###?\s*4\.?\s*SPECIFICATION\s*\n(.*?)(?=###?\s*5\.)",
        content, re.DOTALL
    )
    if not spec_match:
        raise ValueError("Missing SPECIFICATION section")
    result["spec"] = spec_match.group(1).strip()

    # Extract vulnerability type
    vuln_match = re.search(
        r"###?\s*5\.?\s*VULNERABILITY TYPE\s*\n\s*(\S+)",
        content, re.IGNORECASE
    )
    if not vuln_match:
        raise ValueError("Missing VULNERABILITY TYPE section")
    result["vuln_type"] = vuln_match.group(1).strip().lower()

    # Extract severity
    sev_match = re.search(
        r"###?\s*6\.?\s*SEVERITY\s*\n\s*(\S+)",
        content, re.IGNORECASE
    )
    if not sev_match:
        raise ValueError("Missing SEVERITY section")
    result["severity"] = sev_match.group(1).strip().lower()

    # Extract Dafny spec (optional — present in 8-section format)
    try:
        dafny_match = re.search(
            r"###?\s*8\.?\s*DAFNY\s*SPECIFICATION.*?"
            r"```dafny\s*\n(.*?)```",
            content, re.DOTALL | re.IGNORECASE
        )
        if dafny_match:
            result["dafny_spec"] = dafny_match.group(1).strip()
    except Exception:
        pass

    return result


def validate_parsed(data: dict) -> bool:
    """Quick sanity check on parsed data. Returns True if looks OK."""
    code_fields = ["bug_c", "fix_c", "fix_rs", "test_c"]
    for key in code_fields:
        if not data.get(key) or len(data[key].strip()) < 10:
            return False

    if not data.get("spec") or len(data["spec"].strip()) < 20:
        return False

    valid_types = {
        "buffer_overflow", "use_after_free", "integer_overflow",
        "null_pointer_dereference", "format_string", "race_condition", "other"
    }
    if data.get("vuln_type", "").strip() not in valid_types:
        return False

    if data.get("severity", "").strip() not in {"high", "medium", "low"}:
        return False

    return True


# ======================================================================
# File saving
# ======================================================================
def save_example(example_id: str, cve_id: str, data: dict,
                 model_used: str, cost: float, attempts: int,
                 cve_data: dict, patch_data: dict,
                 dafny_verified: str = None):
    """Save a complete example to benchmark/example_NNN/."""
    example_dir = BENCHMARK_DIR / example_id
    example_dir.mkdir(parents=True, exist_ok=True)

    # Core files
    files = {
        "bug.c": data["bug_c"],
        "fix.c": data["fix_c"],
        "fix.rs": data["fix_rs"],
        "spec.txt": data["spec"],
        "test.c": data["test_c"],
    }
    for filename, content in files.items():
        with open(example_dir / filename, "w", encoding="utf-8") as f:
            f.write(content + "\n")

    # Dafny spec (if present)
    has_dafny = False
    if data.get("dafny_spec"):
        with open(example_dir / "spec.dfy", "w", encoding="utf-8") as f:
            f.write(data["dafny_spec"] + "\n")
        has_dafny = True

        # Run Dafny verifier
        verified, proof_output = _run_dafny_verify(example_dir / "spec.dfy")
        with open(example_dir / "proof.txt", "w", encoding="utf-8") as f:
            f.write(f"Status: {verified}\n")
            f.write(f"Model: {model_used}\n")
            f.write(f"Timestamp: {datetime.now(timezone.utc).isoformat()}\n")
            f.write(f"\n--- Dafny Output ---\n{proof_output}\n")
        dafny_verified = verified

    # Write info.yaml with full tracking metadata
    metadata = {
        "cve": cve_id,
        "vulnerability_type": data["vuln_type"],
        "severity": data["severity"],
        "source": "real_patch" if patch_data.get("patch_found") else "cve_description",
        "commit_url": patch_data.get("commit_url"),
        "patch_file": (
            patch_data["files_changed"][0]["filename"]
            if patch_data.get("files_changed") else None
        ),
        "cvss_score": cve_data.get("cvss_score", 0.0),
        "cwe_id": cve_data.get("cwe_id", ""),
        "created_with": model_used,
        "generation_cost_usd": round(cost, 6),
        "generation_attempts": attempts,
        "generation_timestamp": datetime.now(timezone.utc).isoformat(),
        "validated": False,
        "validation_results": None,
        "dafny_spec": has_dafny,
        "dafny_verified": dafny_verified == "VERIFIED" if dafny_verified else False,
        "dafny_needs_review": (
            dafny_verified != "VERIFIED" if dafny_verified else not has_dafny
        ),
    }
    with open(example_dir / "info.yaml", "w", encoding="utf-8") as f:
        yaml.dump(metadata, f, default_flow_style=False)

    return example_dir


def _run_dafny_verify(dfy_path: Path) -> tuple:
    """Run `dafny verify` on a .dfy file."""
    try:
        proc = subprocess.run(
            ["dafny", "verify", str(dfy_path)],
            capture_output=True, text=True, timeout=30,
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
# Prompt building
# ======================================================================
def build_prompt(cve_data: dict, patch_data: dict,
                 include_dafny: bool = True) -> str:
    """
    Build the GPT prompt from real CVE + patch data.
    Uses FULL_EXAMPLE_PROMPT if we have real patch code,
    falls back to DESCRIPTION_ONLY_PROMPT if not.
    When include_dafny=False, strips the Dafny section from the prompt.
    """
    if patch_data.get("patch_found") and patch_data.get("files_changed"):
        # We have REAL code — best case
        best_file = patch_data["files_changed"][0]
        prompt = FULL_EXAMPLE_PROMPT.format(
            cve_id=cve_data["cve_id"],
            description=cve_data.get("description", "")[:500],
            severity=cve_data.get("severity", "unknown"),
            cvss_score=cve_data.get("cvss_score", 0.0),
            cwe_id=cve_data.get("cwe_id", ""),
            vuln_type=cve_data.get("cwe_name", "other"),
            patch_filename=best_file["filename"],
            commit_url=patch_data.get("commit_url", "unknown"),
            old_code=best_file["old_code"][:2000],
            new_code=best_file["new_code"][:2000],
        )
    else:
        # No patch code — fall back to description
        ref_urls = "\n".join(
            r["url"] for r in cve_data.get("references", [])[:5]
        )
        prompt = DESCRIPTION_ONLY_PROMPT.format(
            cve_id=cve_data["cve_id"],
            description=cve_data.get("description", "")[:500],
            severity=cve_data.get("severity", "unknown"),
            cvss_score=cve_data.get("cvss_score", 0.0),
            cwe_id=cve_data.get("cwe_id", ""),
            vuln_type=cve_data.get("cwe_name", "other"),
            reference_urls=ref_urls or "None available",
        )

    if not include_dafny:
        # Strip the Dafny section (section 8) from the prompt
        prompt = re.sub(
            r"### 8\. DAFNY SPECIFICATION.*",
            "", prompt, flags=re.DOTALL
        ).rstrip()

    return prompt


# ======================================================================
# CVE list loading
# ======================================================================
def load_cve_list() -> list:
    """Load CVE IDs from data/cve_list.txt (one per line, # comments OK)."""
    if not CVE_LIST_PATH.exists():
        log_error(f"CVE list not found at {CVE_LIST_PATH}")
        log_info("Create data/cve_list.txt with one CVE ID per line.")
        return []

    cves = []
    with open(CVE_LIST_PATH, "r", encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if line and not line.startswith("#"):
                cves.append(line)
    return cves


# ======================================================================
# Main pipeline
# ======================================================================
def main():
    parser = argparse.ArgumentParser(
        description="Generate SecureCodeBench examples from real CVE data"
    )
    parser.add_argument("--limit", type=int, default=None,
                        help="Max number of examples to generate this run")
    parser.add_argument("--retry", action="store_true",
                        help="Retry previously failed CVEs")
    parser.add_argument("--no-dafny", action="store_true",
                        help="Skip Dafny spec generation")
    args = parser.parse_args()

    include_dafny = not args.no_dafny

    # Setup
    setup_logging()
    log_info("=" * 60)
    log_info("SecureCodeBench — Generation Pipeline")
    log_info("  Source: Real CVE patches from NVD + GitHub")
    log_info(f"  Dafny: {'ENABLED (Option A)' if include_dafny else 'DISABLED'}")
    log_info("=" * 60)

    cost_tracker = CostTracker()
    checkpoint = CheckpointManager("generation")
    api = APIClient(cost_tracker=cost_tracker)
    fetcher = CVEFetcher()

    log_info(f"Budget: {cost_tracker.get_summary()}")

    # Load CVE list and initialize checkpoint
    cve_list = load_cve_list()
    if not cve_list:
        log_error("No CVEs to process. Add CVEs to data/cve_list.txt")
        return

    checkpoint.initialize(cve_list)

    # Determine what to process
    pending = checkpoint.get_pending()
    if args.retry:
        retryable = checkpoint.get_retryable_failures(max_attempts=5)
        if retryable:
            log_info(f"Adding {len(retryable)} retryable failures to queue")
            pending = retryable + pending

    if args.limit:
        pending = pending[:args.limit]

    log_info(f"Processing {len(pending)} CVEs this run")

    # Save run metadata
    save_run_metadata({
        "script": "generate_examples",
        "start_time": datetime.now(timezone.utc).isoformat(),
        "args": vars(args),
        "total_cves": len(cve_list),
        "processing_this_run": len(pending),
        "budget_at_start": cost_tracker.total_spent,
        "dafny_enabled": include_dafny,
    })

    # Graceful shutdown handler
    shutdown_requested = False

    def handle_signal(signum, frame):
        nonlocal shutdown_requested
        if shutdown_requested:
            log_warn("Force quit. Saving state...")
            checkpoint.save()
            cost_tracker.generate_report()
            sys.exit(1)
        shutdown_requested = True
        log_warn("Shutdown requested (Ctrl+C). Finishing current item...")

    signal.signal(signal.SIGINT, handle_signal)

    # --------------- Main loop ---------------
    generated = 0
    failed = 0
    session_cost = 0.0
    real_patch_count = 0
    description_only_count = 0

    for i, cve_id in enumerate(pending):
        if shutdown_requested:
            log_info("Graceful shutdown: saving state and exiting.")
            break

        # Budget check
        try:
            cost_tracker.check_budget()
        except BudgetExceededError as e:
            log_error(str(e))
            log_info("Stopping generation due to budget limit.")
            break

        example_num = len(checkpoint.completed) + 1
        example_id = f"example_{example_num:03d}"
        log_info(
            f"[{i + 1}/{len(pending)}] {cve_id} -> {example_id}"
        )

        checkpoint.mark_in_progress(cve_id)
        start_time = time.time()

        try:
            # --- Step 1: Fetch real CVE data from NVD ---
            log_info(f"  Fetching CVE data from NVD...")
            cve_data = fetcher.fetch_cve(cve_id)

            if cve_data.get("error"):
                log_warn(f"  NVD error: {cve_data['error']}")

            # --- Step 2: Fetch real patch from GitHub ---
            patch_data = {"patch_found": False}
            if cve_data.get("github_commits") or cve_data.get("patch_urls"):
                log_info(f"  Fetching patch from GitHub...")
                patch_data = fetcher.fetch_patch(cve_data)

            if patch_data.get("patch_found"):
                n_files = len(patch_data["files_changed"])
                log_ok(f"  Real patch found! ({n_files} C file(s))")
                real_patch_count += 1
            else:
                log_warn(f"  No patch found — using CVE description fallback")
                description_only_count += 1

            # --- Step 3: Build prompt with real data and call GPT ---
            prompt = build_prompt(cve_data, patch_data,
                                  include_dafny=include_dafny)

            result = api.call_with_fallback(
                prompt=prompt,
                system_prompt=SYSTEM_PROMPT,
                validate_fn=lambda content: _try_parse(content),
            )

            parsed = parse_gpt_response(result["content"])
            if not validate_parsed(parsed):
                raise ValueError("Parsed data failed sanity checks")

            duration = time.time() - start_time
            total_cost = result["cost_usd"]

            # --- Step 4: Save everything ---
            example_dir = save_example(
                example_id=example_id,
                cve_id=cve_id,
                data=parsed,
                model_used=result["model"],
                cost=total_cost,
                attempts=result.get("attempts", 1),
                cve_data=cve_data,
                patch_data=patch_data,
            )

            # Count files saved
            files_created = [
                "bug.c", "fix.c", "fix.rs",
                "spec.txt", "info.yaml", "test.c",
            ]
            if parsed.get("dafny_spec"):
                files_created.extend(["spec.dfy", "proof.txt"])

            checkpoint.mark_completed(cve_id, {
                "example_id": example_id,
                "model": result["model"],
                "cost": total_cost,
                "attempts": result.get("attempts", 1),
                "source": "real_patch" if patch_data.get("patch_found") else "description",
                "has_dafny": bool(parsed.get("dafny_spec")),
            })

            log_generation({
                "cve_id": cve_id,
                "example_id": example_id,
                "model_used": result["model"],
                "tokens_in": result["tokens_in"],
                "tokens_out": result["tokens_out"],
                "cost_usd": total_cost,
                "attempt": result.get("attempts", 1),
                "status": "success",
                "source": "real_patch" if patch_data.get("patch_found") else "description",
                "files_created": files_created,
                "duration_seconds": round(duration, 2),
                "error": None,
            })

            log_ok(
                f"  Saved {example_id}/ ({len(files_created)} files) | "
                f"Model: {result['model']} | "
                f"Cost: ${total_cost:.4f} | "
                f"{duration:.1f}s"
            )
            generated += 1
            session_cost += total_cost

        except BudgetExceededError as e:
            log_error(str(e))
            checkpoint.mark_failed(cve_id, {
                "last_error": "BudgetExceeded",
                "message": str(e),
            })
            break

        except Exception as e:
            duration = time.time() - start_time
            failed += 1
            log_error(f"  Failed on {cve_id}: {e}")
            log_error_detail(
                cve_id=cve_id,
                phase="generation",
                attempt=0,
                model="unknown",
                error_type=type(e).__name__,
                message=str(e),
            )
            checkpoint.mark_failed(cve_id, {
                "last_error": type(e).__name__,
                "message": str(e),
            })

            log_generation({
                "cve_id": cve_id,
                "example_id": None,
                "model_used": "unknown",
                "tokens_in": 0,
                "tokens_out": 0,
                "cost_usd": 0,
                "attempt": 0,
                "status": "failed",
                "files_created": [],
                "duration_seconds": round(duration, 2),
                "error": str(e),
            })

        # Rate limit delay
        if i < len(pending) - 1 and not shutdown_requested:
            api.rate_limit_delay()

    # --------------- Summary ---------------
    log_info("=" * 60)
    log_info("Generation Run Complete")
    log_info(f"  Generated:       {generated}")
    log_info(f"  Failed:          {failed}")
    log_info(f"  Real patches:    {real_patch_count}")
    log_info(f"  Description-only: {description_only_count}")
    log_info(f"  Session cost:    ${session_cost:.4f}")
    log_info(f"  {cost_tracker.get_summary()}")
    log_info(f"  Progress: {checkpoint.get_progress_summary()}")
    log_info("=" * 60)

    cost_tracker.generate_report()


def _try_parse(content: str) -> bool:
    """Validation function for call_with_fallback."""
    try:
        data = parse_gpt_response(content)
        return validate_parsed(data)
    except Exception:
        return False


if __name__ == "__main__":
    main()
