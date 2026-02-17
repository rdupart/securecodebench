"""
CVE data fetcher for SecureCodeBench.

Fetches REAL vulnerability data from:
  1. NVD API (NIST National Vulnerability Database) — CVE metadata, severity, CWE
  2. GitHub — actual patch commits linked from CVE references

The pipeline finds real vulnerable code and real fixes, NOT GPT-generated fakes.

NVD API: https://services.nvd.nist.gov/rest/json/cves/2.0/
  - Free, no API key required (rate limited to ~5 req/30s without key)
  - Returns descriptions, severity scores, CWE types, and reference URLs

GitHub: Extracts commit diffs from patch URLs found in CVE references.
"""

import json
import re
import time
from pathlib import Path
from urllib.parse import urlparse

import requests

from scripts.logger import log_info, log_warn, log_debug

# NVD API base
NVD_API_BASE = "https://services.nvd.nist.gov/rest/json/cves/2.0"

# Rate limit: NVD allows ~5 requests per 30 seconds without an API key
NVD_DELAY_SEC = 6.0


class CVEFetcher:
    """Fetches real CVE data from NVD and patches from GitHub."""

    def __init__(self, cache_dir: str = None):
        self.cache_dir = Path(cache_dir) if cache_dir else (
            Path(__file__).resolve().parent.parent / "data" / "cve_cache"
        )
        self.cache_dir.mkdir(parents=True, exist_ok=True)
        self.session = requests.Session()
        self.session.headers.update({
            "User-Agent": "SecureCodeBench/1.0 (research benchmark)"
        })

    # ------------------------------------------------------------------
    # NVD API
    # ------------------------------------------------------------------
    def fetch_cve(self, cve_id: str) -> dict:
        """
        Fetch full CVE data from NVD. Returns structured dict with:
          - cve_id, description, severity, cvss_score, cwe_id, cwe_name
          - references (list of URLs, especially patch/commit links)
          - patch_urls (filtered GitHub commit/patch URLs)

        Uses local cache to avoid repeated API calls.
        """
        cache_file = self.cache_dir / f"{cve_id}.json"
        if cache_file.exists():
            log_debug(f"Cache hit for {cve_id}")
            with open(cache_file, "r", encoding="utf-8") as f:
                return json.load(f)

        log_info(f"Fetching {cve_id} from NVD API...")
        url = NVD_API_BASE
        params = {"cveId": cve_id}

        try:
            resp = self.session.get(url, params=params, timeout=30)
            resp.raise_for_status()
            data = resp.json()
        except requests.RequestException as e:
            log_warn(f"NVD API error for {cve_id}: {e}")
            return self._empty_result(cve_id, str(e))

        # Parse the NVD response
        result = self._parse_nvd_response(cve_id, data)

        # Cache it
        with open(cache_file, "w", encoding="utf-8") as f:
            json.dump(result, f, indent=2)

        # Rate limit
        time.sleep(NVD_DELAY_SEC)
        return result

    def _parse_nvd_response(self, cve_id: str, data: dict) -> dict:
        """Parse NVD API v2.0 response into our format."""
        result = {
            "cve_id": cve_id,
            "description": "",
            "severity": "unknown",
            "cvss_score": 0.0,
            "cwe_id": "",
            "cwe_name": "",
            "references": [],
            "patch_urls": [],
            "github_commits": [],
            "raw_patch_data": None,
            "error": None,
        }

        vulns = data.get("vulnerabilities", [])
        if not vulns:
            result["error"] = "No vulnerability data returned"
            return result

        cve_data = vulns[0].get("cve", {})

        # Description
        descriptions = cve_data.get("descriptions", [])
        for desc in descriptions:
            if desc.get("lang") == "en":
                result["description"] = desc.get("value", "")
                break

        # CVSS score + severity
        metrics = cve_data.get("metrics", {})
        for version in ["cvssMetricV31", "cvssMetricV30", "cvssMetricV2"]:
            if version in metrics:
                metric = metrics[version][0]
                cvss = metric.get("cvssData", {})
                result["cvss_score"] = cvss.get("baseScore", 0.0)
                result["severity"] = cvss.get("baseSeverity", "unknown").lower()
                break

        # CWE
        weaknesses = cve_data.get("weaknesses", [])
        for w in weaknesses:
            for desc in w.get("description", []):
                cwe_val = desc.get("value", "")
                if cwe_val.startswith("CWE-"):
                    result["cwe_id"] = cwe_val
                    result["cwe_name"] = _cwe_to_vuln_type(cwe_val)
                    break

        # References — collect all, filter for patches
        references = cve_data.get("references", [])
        for ref in references:
            url = ref.get("url", "")
            tags = ref.get("tags", [])
            result["references"].append({
                "url": url,
                "tags": tags,
            })

            # Identify patch/commit URLs
            if _is_patch_url(url):
                result["patch_urls"].append(url)

            # Specifically identify GitHub commits
            gh_commit = _extract_github_commit(url)
            if gh_commit:
                result["github_commits"].append(gh_commit)

        return result

    # ------------------------------------------------------------------
    # GitHub patch fetching
    # ------------------------------------------------------------------
    def fetch_patch(self, cve_data: dict) -> dict:
        """
        Given CVE data with github_commits, fetch the actual diff.
        Returns dict with:
          - patch_found: bool
          - files_changed: list of {filename, old_code, new_code, patch}
          - commit_url, commit_message
        """
        patch_result = {
            "patch_found": False,
            "files_changed": [],
            "commit_url": None,
            "commit_message": None,
            "error": None,
        }

        # Try GitHub commits first
        for commit_info in cve_data.get("github_commits", []):
            try:
                result = self._fetch_github_commit(commit_info)
                if result and result["files_changed"]:
                    return result
            except Exception as e:
                log_debug(f"GitHub commit fetch failed: {e}")

        # Try raw patch URLs
        for url in cve_data.get("patch_urls", []):
            try:
                result = self._fetch_raw_patch_url(url)
                if result and result["files_changed"]:
                    return result
            except Exception as e:
                log_debug(f"Patch URL fetch failed: {e}")

        patch_result["error"] = "No fetchable patch found in references"
        return patch_result

    def _fetch_github_commit(self, commit_info: dict) -> dict:
        """Fetch a GitHub commit diff via API."""
        owner = commit_info["owner"]
        repo = commit_info["repo"]
        sha = commit_info.get("sha")

        # If this is a PR, fetch the merge commit SHA first
        if not sha and commit_info.get("pr_number"):
            pr_url = (
                f"https://api.github.com/repos/{owner}/{repo}"
                f"/pulls/{commit_info['pr_number']}"
            )
            try:
                pr_resp = self.session.get(pr_url, timeout=30)
                if pr_resp.status_code == 200:
                    sha = pr_resp.json().get("merge_commit_sha")
            except Exception:
                pass
            if not sha:
                return None

        # GitHub API for commit details
        api_url = f"https://api.github.com/repos/{owner}/{repo}/commits/{sha}"
        log_debug(f"Fetching GitHub commit: {api_url}")

        resp = self.session.get(api_url, timeout=30)
        if resp.status_code != 200:
            return None

        data = resp.json()
        commit_msg = data.get("commit", {}).get("message", "")

        files_changed = []
        for file_info in data.get("files", []):
            filename = file_info.get("filename", "")
            # Only care about C/C++ files for our benchmark
            if not _is_c_file(filename):
                continue

            patch_text = file_info.get("patch", "")
            if not patch_text:
                continue

            # Extract old (vulnerable) and new (fixed) code from the diff
            old_code, new_code = _parse_unified_diff(patch_text)

            files_changed.append({
                "filename": filename,
                "old_code": old_code,
                "new_code": new_code,
                "patch": patch_text,
                "additions": file_info.get("additions", 0),
                "deletions": file_info.get("deletions", 0),
            })

        # Sort by relevance (smaller files more likely to be the core fix)
        files_changed.sort(
            key=lambda f: f["additions"] + f["deletions"]
        )

        return {
            "patch_found": len(files_changed) > 0,
            "files_changed": files_changed,
            "commit_url": f"https://github.com/{owner}/{repo}/commit/{sha}",
            "commit_message": commit_msg,
            "error": None,
        }

    def _fetch_raw_patch_url(self, url: str) -> dict:
        """Try fetching a .patch or diff URL directly."""
        # For GitHub commit URLs, append .patch
        patch_url = url
        if "github.com" in url and "/commit/" in url:
            patch_url = url.rstrip("/") + ".patch"

        try:
            resp = self.session.get(patch_url, timeout=30)
            if resp.status_code == 200:
                patch_text = resp.text
                # Try to extract C file changes from the raw patch
                files = _parse_raw_patch(patch_text)
                return {
                    "patch_found": len(files) > 0,
                    "files_changed": files,
                    "commit_url": url,
                    "commit_message": "",
                    "error": None,
                }
        except Exception:
            pass
        return None

    def _empty_result(self, cve_id: str, error: str) -> dict:
        return {
            "cve_id": cve_id,
            "description": "",
            "severity": "unknown",
            "cvss_score": 0.0,
            "cwe_id": "",
            "cwe_name": "",
            "references": [],
            "patch_urls": [],
            "github_commits": [],
            "raw_patch_data": None,
            "error": error,
        }


# ======================================================================
# Helper functions
# ======================================================================
def _is_patch_url(url: str) -> bool:
    """Check if a URL looks like a patch/commit/diff link."""
    patterns = [
        r"github\.com/.+/commit/",
        r"github\.com/.+/pull/\d+",
        r"git\..*\.org/.+/commit/",
        r"\.patch$",
        r"\.diff$",
        r"cgit.*diff",
        r"gitweb.*commitdiff",
    ]
    return any(re.search(p, url, re.IGNORECASE) for p in patterns)


def _extract_github_commit(url: str) -> dict:
    """
    Extract owner/repo/sha from a GitHub commit URL.
    Also handles GitHub pull request merge commits.
    Returns None if not a GitHub commit URL.
    """
    # Match: https://github.com/owner/repo/commit/sha
    match = re.match(
        r"https?://github\.com/([^/]+)/([^/]+)/commit/([a-f0-9]+)",
        url
    )
    if match:
        return {
            "owner": match.group(1),
            "repo": match.group(2),
            "sha": match.group(3),
            "url": url,
        }
    # Match pull request URLs — we'll fetch the merge commit later
    match = re.match(
        r"https?://github\.com/([^/]+)/([^/]+)/pull/(\d+)",
        url
    )
    if match:
        return {
            "owner": match.group(1),
            "repo": match.group(2),
            "sha": None,
            "pr_number": match.group(3),
            "url": url,
        }
    return None


def _is_c_file(filename: str) -> bool:
    """Check if a filename is a C/C++ source file."""
    return filename.lower().endswith((".c", ".h", ".cpp", ".cc", ".cxx"))


def _parse_unified_diff(patch_text: str) -> tuple:
    """
    Parse a unified diff to extract old (removed) and new (added) lines.
    Returns (old_code, new_code) as strings.
    """
    old_lines = []
    new_lines = []

    for line in patch_text.split("\n"):
        if line.startswith("@@"):
            continue
        elif line.startswith("-") and not line.startswith("---"):
            old_lines.append(line[1:])  # Strip the leading -
        elif line.startswith("+") and not line.startswith("+++"):
            new_lines.append(line[1:])  # Strip the leading +
        else:
            # Context line — part of both old and new
            clean = line[1:] if line.startswith(" ") else line
            old_lines.append(clean)
            new_lines.append(clean)

    return "\n".join(old_lines), "\n".join(new_lines)


def _parse_raw_patch(patch_text: str) -> list:
    """Parse a full raw patch file to extract per-file diffs for C files."""
    files = []
    current_file = None
    current_patch_lines = []

    for line in patch_text.split("\n"):
        if line.startswith("diff --git"):
            # Save previous file
            if current_file and _is_c_file(current_file):
                old, new = _parse_unified_diff("\n".join(current_patch_lines))
                if old.strip() or new.strip():
                    files.append({
                        "filename": current_file,
                        "old_code": old,
                        "new_code": new,
                        "patch": "\n".join(current_patch_lines),
                        "additions": 0,
                        "deletions": 0,
                    })
            # Start new file
            match = re.search(r"b/(.+)$", line)
            current_file = match.group(1) if match else None
            current_patch_lines = []
        else:
            current_patch_lines.append(line)

    # Don't forget last file
    if current_file and _is_c_file(current_file):
        old, new = _parse_unified_diff("\n".join(current_patch_lines))
        if old.strip() or new.strip():
            files.append({
                "filename": current_file,
                "old_code": old,
                "new_code": new,
                "patch": "\n".join(current_patch_lines),
                "additions": 0,
                "deletions": 0,
            })

    return files


# Map common CWE IDs to our vulnerability type categories
CWE_MAP = {
    "CWE-119": "buffer_overflow",
    "CWE-120": "buffer_overflow",
    "CWE-121": "buffer_overflow",
    "CWE-122": "buffer_overflow",
    "CWE-125": "buffer_overflow",       # Out-of-bounds Read
    "CWE-787": "buffer_overflow",       # Out-of-bounds Write
    "CWE-416": "use_after_free",
    "CWE-415": "use_after_free",        # Double Free
    "CWE-190": "integer_overflow",
    "CWE-191": "integer_overflow",
    "CWE-476": "null_pointer_dereference",
    "CWE-134": "format_string",
    "CWE-362": "race_condition",
}


def _cwe_to_vuln_type(cwe_id: str) -> str:
    """Map a CWE ID to our vulnerability type category."""
    return CWE_MAP.get(cwe_id, "other")


# ======================================================================
# CLI: python -m scripts.cve_fetcher CVE-2021-3156
# ======================================================================
if __name__ == "__main__":
    import sys
    from scripts.logger import setup_logging

    setup_logging()

    if len(sys.argv) < 2:
        print("Usage: python -m scripts.cve_fetcher <CVE-ID>")
        print("Example: python -m scripts.cve_fetcher CVE-2021-3156")
        sys.exit(1)

    fetcher = CVEFetcher()
    cve_id = sys.argv[1]

    # Fetch CVE data
    cve_data = fetcher.fetch_cve(cve_id)
    print(f"\n=== {cve_id} ===")
    print(f"Description: {cve_data['description'][:200]}...")
    print(f"Severity: {cve_data['severity']} (CVSS {cve_data['cvss_score']})")
    print(f"CWE: {cve_data['cwe_id']} ({cve_data['cwe_name']})")
    print(f"Patch URLs: {len(cve_data['patch_urls'])}")
    print(f"GitHub commits: {len(cve_data['github_commits'])}")

    for commit in cve_data["github_commits"]:
        print(f"  -> {commit['url']}")

    # Try fetching the patch
    if cve_data["github_commits"] or cve_data["patch_urls"]:
        print("\nFetching patch...")
        patch = fetcher.fetch_patch(cve_data)
        if patch["patch_found"]:
            print(f"Patch found! {len(patch['files_changed'])} C file(s) changed")
            for f in patch["files_changed"][:3]:
                print(f"\n  File: {f['filename']}")
                print(f"  Old code ({len(f['old_code'])} chars):")
                for line in f["old_code"].split("\n")[:5]:
                    print(f"    {line}")
                print(f"  New code ({len(f['new_code'])} chars):")
                for line in f["new_code"].split("\n")[:5]:
                    print(f"    {line}")
        else:
            print(f"No patch found: {patch.get('error')}")
    else:
        print("\nNo patch URLs found in CVE references.")
