"""
Automatically collect CVE IDs from the NVD API for SecureCodeBench.

Searches NVD for real C/C++ memory-safety vulnerabilities by CWE type,
filters by severity, and builds the data/cve_list.txt file.

NVD API v2.0: free, no key needed, rate-limited to ~5 req/30s.

Usage:
    python -m scripts.collect_cves                    # Collect 500 CVEs
    python -m scripts.collect_cves --target 100       # Collect 100
    python -m scripts.collect_cves --append            # Add to existing list
"""

import argparse
import json
import time
from datetime import datetime
from pathlib import Path

import requests

from scripts.logger import setup_logging, log_info, log_ok, log_warn, log_error

PROJECT_ROOT = Path(__file__).resolve().parent.parent
CVE_LIST_PATH = PROJECT_ROOT / "data" / "cve_list.txt"
COLLECT_LOG_PATH = PROJECT_ROOT / "logs" / "cve_collection_log.json"

NVD_API = "https://services.nvd.nist.gov/rest/json/cves/2.0"

# CWE IDs we care about — memory safety vulnerabilities in C/C++
TARGET_CWES = {
    "CWE-119": "Buffer Errors",
    "CWE-120": "Classic Buffer Overflow",
    "CWE-121": "Stack-based Buffer Overflow",
    "CWE-122": "Heap-based Buffer Overflow",
    "CWE-125": "Out-of-bounds Read",
    "CWE-787": "Out-of-bounds Write",
    "CWE-416": "Use After Free",
    "CWE-415": "Double Free",
    "CWE-190": "Integer Overflow",
    "CWE-191": "Integer Underflow",
    "CWE-476": "NULL Pointer Dereference",
    "CWE-134": "Format String Vulnerability",
    "CWE-362": "Race Condition",
    "CWE-401": "Memory Leak",
    "CWE-770": "Uncontrolled Resource Consumption",
}

# NVD rate limit: ~5 requests per 30 seconds without an API key
NVD_DELAY = 6.5


def search_nvd(cwe_id: str, start_index: int = 0,
               results_per_page: int = 100) -> dict:
    """Query NVD API for CVEs matching a CWE ID."""
    params = {
        "cweId": cwe_id,
        "cvssV3Severity": "HIGH",
        "resultsPerPage": results_per_page,
        "startIndex": start_index,
    }

    resp = requests.get(NVD_API, params=params, timeout=30, headers={
        "User-Agent": "SecureCodeBench/1.0 (research benchmark)"
    })
    resp.raise_for_status()
    return resp.json()


def extract_cve_ids(nvd_response: dict, min_cvss: float = 7.0) -> list:
    """
    Extract qualifying CVE IDs from an NVD response.
    Filters for:
      - CVSS >= min_cvss
      - Has a description (not rejected/reserved)
      - Published between 2010-2025
    """
    results = []
    for vuln in nvd_response.get("vulnerabilities", []):
        cve = vuln.get("cve", {})
        cve_id = cve.get("id", "")

        # Skip rejected/reserved
        status = cve.get("vulnStatus", "")
        if status in ("Rejected", "Reserved"):
            continue

        # Check description exists
        descriptions = cve.get("descriptions", [])
        desc_text = ""
        for d in descriptions:
            if d.get("lang") == "en":
                desc_text = d.get("value", "")
                break
        if not desc_text or "** RESERVED **" in desc_text:
            continue

        # Check CVSS score
        cvss_score = 0.0
        metrics = cve.get("metrics", {})
        for version in ["cvssMetricV31", "cvssMetricV30"]:
            if version in metrics:
                cvss_score = metrics[version][0].get(
                    "cvssData", {}
                ).get("baseScore", 0.0)
                break

        if cvss_score < min_cvss:
            continue

        # Check year (2010-2025)
        published = cve.get("published", "")
        if published:
            try:
                year = int(published[:4])
                if year < 2010 or year > 2025:
                    continue
            except ValueError:
                continue

        results.append({
            "cve_id": cve_id,
            "cvss": cvss_score,
            "description_length": len(desc_text),
        })

    return results


def collect_cves(target: int = 500) -> list:
    """
    Collect CVE IDs from NVD across all target CWE types.
    Distributes across CWE categories for variety.
    Returns list of CVE ID strings.
    """
    setup_logging()
    log_info("=" * 60)
    log_info("SecureCodeBench — CVE Collection")
    log_info(f"Target: {target} CVEs across {len(TARGET_CWES)} CWE types")
    log_info("=" * 60)

    all_cves = {}  # cve_id -> {cvss, cwe}
    cves_per_cwe = max(target // len(TARGET_CWES), 20)

    for cwe_id, cwe_name in TARGET_CWES.items():
        if len(all_cves) >= target:
            break

        log_info(f"Searching {cwe_id} ({cwe_name})...")
        remaining_for_cwe = cves_per_cwe
        start_index = 0

        while remaining_for_cwe > 0:
            try:
                batch_size = min(remaining_for_cwe + 20, 100)
                data = search_nvd(cwe_id, start_index=start_index,
                                  results_per_page=batch_size)

                total_results = data.get("totalResults", 0)
                cve_list = extract_cve_ids(data)

                new_count = 0
                for cve_info in cve_list:
                    cid = cve_info["cve_id"]
                    if cid not in all_cves:
                        all_cves[cid] = {
                            "cvss": cve_info["cvss"],
                            "cwe": cwe_id,
                            "cwe_name": cwe_name,
                        }
                        new_count += 1
                        remaining_for_cwe -= 1

                    if len(all_cves) >= target:
                        break

                log_ok(
                    f"  {cwe_id}: +{new_count} new "
                    f"(page had {len(cve_list)} qualifying, "
                    f"{total_results} total in NVD)"
                )

                # If we got fewer results than requested, no more pages
                if len(data.get("vulnerabilities", [])) < batch_size:
                    break
                if remaining_for_cwe <= 0:
                    break

                start_index += batch_size
                time.sleep(NVD_DELAY)

            except requests.exceptions.HTTPError as e:
                if "403" in str(e):
                    log_warn(f"  Rate limited on {cwe_id}. Waiting 30s...")
                    time.sleep(30)
                    continue
                else:
                    log_error(f"  HTTP error on {cwe_id}: {e}")
                    break
            except Exception as e:
                log_error(f"  Error on {cwe_id}: {e}")
                break

        log_info(
            f"  Total so far: {len(all_cves)} CVEs"
        )
        time.sleep(NVD_DELAY)

    # Sort by CVSS score (highest first)
    sorted_cves = sorted(
        all_cves.items(),
        key=lambda x: x[1]["cvss"],
        reverse=True
    )

    cve_ids = [cve_id for cve_id, _ in sorted_cves]

    log_info("=" * 60)
    log_info(f"Collection Complete: {len(cve_ids)} CVEs")

    # Distribution report
    cwe_counts = {}
    for _, info in sorted_cves:
        cwe = info["cwe"]
        cwe_counts[cwe] = cwe_counts.get(cwe, 0) + 1

    log_info("Distribution by CWE:")
    for cwe, count in sorted(cwe_counts.items(),
                              key=lambda x: x[1], reverse=True):
        name = TARGET_CWES.get(cwe, "")
        log_info(f"  {cwe} ({name}): {count}")

    log_info("=" * 60)

    return cve_ids


def save_cve_list(cve_ids: list, append: bool = False):
    """Save CVE IDs to data/cve_list.txt."""
    existing = set()
    if append and CVE_LIST_PATH.exists():
        with open(CVE_LIST_PATH, "r", encoding="utf-8") as f:
            for line in f:
                line = line.strip()
                if line and not line.startswith("#"):
                    existing.add(line)

    new_ids = [cid for cid in cve_ids if cid not in existing]

    mode = "a" if append else "w"
    with open(CVE_LIST_PATH, mode, encoding="utf-8") as f:
        if not append:
            f.write("# SecureCodeBench CVE List\n")
            f.write("# Auto-generated from NVD API\n")
            f.write(f"# Generated: {datetime.now().isoformat()}\n")
            f.write(f"# Total: {len(cve_ids)} CVEs\n")
            f.write(f"# Criteria: CVSS >= 7.0, CWE memory-safety types\n\n")

            for cid in cve_ids:
                f.write(f"{cid}\n")
        else:
            f.write(f"\n# --- Added {datetime.now().strftime('%Y-%m-%d %H:%M')} "
                    f"({len(new_ids)} new) ---\n")
            for cid in new_ids:
                f.write(f"{cid}\n")

    total = len(existing) + len(new_ids) if append else len(cve_ids)
    log_ok(f"Saved {total} CVE IDs to {CVE_LIST_PATH}")
    if append:
        log_info(f"  ({len(new_ids)} new, {len(existing)} already existed)")

    return total


def main():
    parser = argparse.ArgumentParser(
        description="Collect CVE IDs from NVD for SecureCodeBench"
    )
    parser.add_argument("--target", type=int, default=500,
                        help="Number of CVEs to collect (default: 500)")
    parser.add_argument("--append", action="store_true",
                        help="Append to existing list instead of replacing")
    args = parser.parse_args()

    cve_ids = collect_cves(target=args.target)
    save_cve_list(cve_ids, append=args.append)

    # Save collection metadata
    COLLECT_LOG_PATH.parent.mkdir(parents=True, exist_ok=True)
    with open(COLLECT_LOG_PATH, "w", encoding="utf-8") as f:
        json.dump({
            "timestamp": datetime.now().isoformat(),
            "target": args.target,
            "collected": len(cve_ids),
            "cve_ids": cve_ids,
        }, f, indent=2)


if __name__ == "__main__":
    main()
