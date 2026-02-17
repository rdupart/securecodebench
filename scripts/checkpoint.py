"""
Checkpoint & resume system for SecureCodeBench.

Saves state after every item so that if the program terminates (crash, Ctrl+C,
budget hit), the next run picks up exactly where it left off with zero
duplicated work or API cost.
"""

import json
import os
import sys
from datetime import datetime, timezone
from pathlib import Path

from scripts.logger import log_info, log_warn

PROJECT_ROOT = Path(__file__).resolve().parent.parent
CHECKPOINTS_DIR = PROJECT_ROOT / "checkpoints"


class CheckpointManager:
    """
    Generic checkpoint manager. Used by generation, validation, and evaluation.

    State file structure:
    {
        "phase": "generation",
        "last_updated": "...",
        "completed": { "item_id": { ...result... }, ... },
        "failed": { "item_id": { "attempts": N, "last_error": "...", ... }, ... },
        "pending": ["item_id", ...],
        "in_progress": null | "item_id",
        "stats": { "total_completed": N, "total_failed": N, ... }
    }
    """

    def __init__(self, phase: str, checkpoint_dir: str = None):
        self.phase = phase
        self.checkpoint_dir = Path(checkpoint_dir) if checkpoint_dir else CHECKPOINTS_DIR
        self.checkpoint_dir.mkdir(parents=True, exist_ok=True)
        self.filepath = self.checkpoint_dir / f"{phase}_state.json"

        self.completed = {}
        self.failed = {}
        self.pending = []
        self.in_progress = None
        self.extra_data = {}

        self._load()

    # ------------------------------------------------------------------
    # Persistence
    # ------------------------------------------------------------------
    def _load(self):
        """Load checkpoint from disk. If in_progress was set, move back to pending."""
        if not self.filepath.exists():
            return

        with open(self.filepath, "r", encoding="utf-8") as f:
            data = json.load(f)

        self.completed = data.get("completed", {})
        self.failed = data.get("failed", {})
        self.pending = data.get("pending", [])
        self.in_progress = data.get("in_progress")
        self.extra_data = data.get("extra_data", {})

        # If something was in_progress (interrupted), move back to pending
        if self.in_progress is not None:
            log_warn(
                f"Checkpoint recovery: '{self.in_progress}' was in_progress "
                f"(interrupted). Moving back to pending."
            )
            if self.in_progress not in self.pending:
                self.pending.insert(0, self.in_progress)
            self.in_progress = None
            self.save()

        completed_count = len(self.completed)
        failed_count = len(self.failed)
        pending_count = len(self.pending)
        total = completed_count + failed_count + pending_count

        log_info(
            f"Resumed {self.phase} checkpoint: "
            f"{completed_count}/{total} complete, "
            f"{failed_count} failed, {pending_count} pending"
        )

    def save(self):
        """Atomic save: write .tmp then rename."""
        data = {
            "phase": self.phase,
            "last_updated": datetime.now(timezone.utc).isoformat(),
            "completed": self.completed,
            "failed": self.failed,
            "pending": self.pending,
            "in_progress": self.in_progress,
            "extra_data": self.extra_data,
            "stats": {
                "total_completed": len(self.completed),
                "total_failed": len(self.failed),
                "total_pending": len(self.pending),
            },
        }
        tmp_path = self.filepath.with_suffix(".tmp")
        with open(tmp_path, "w", encoding="utf-8") as f:
            json.dump(data, f, indent=2, default=str)
        # os.replace can fail on Windows if another process holds a lock.
        # Retry a few times with a short sleep before giving up.
        for attempt in range(5):
            try:
                os.replace(tmp_path, self.filepath)
                return
            except PermissionError:
                import time
                time.sleep(0.1 * (attempt + 1))
        # Final attempt — let it raise if it still fails
        os.replace(tmp_path, self.filepath)

    # ------------------------------------------------------------------
    # Item lifecycle
    # ------------------------------------------------------------------
    def initialize(self, items: list):
        """
        Set the initial list of items to process.
        Skips any that are already completed or failed.
        """
        existing = set(self.completed.keys()) | set(self.failed.keys())
        new_items = [item for item in items if item not in existing]

        # Also keep any pending items not in the new list
        existing_pending = set(self.pending)
        for item in new_items:
            if item not in existing_pending:
                self.pending.append(item)

        self.save()
        log_info(
            f"Initialized {self.phase}: {len(self.pending)} pending, "
            f"{len(self.completed)} already completed, "
            f"{len(self.failed)} previously failed"
        )

    def mark_in_progress(self, item_id: str):
        """Mark an item as in-progress. Save immediately."""
        self.in_progress = item_id
        if item_id in self.pending:
            self.pending.remove(item_id)
        self.save()

    def mark_completed(self, item_id: str, result: dict = None):
        """Mark item as completed with optional result data. Save immediately."""
        self.completed[item_id] = result or {}
        self.in_progress = None
        # Remove from failed if it was there (successful retry)
        self.failed.pop(item_id, None)
        self.save()

    def mark_failed(self, item_id: str, error_info: dict):
        """Mark item as failed with error details. Save immediately."""
        existing = self.failed.get(item_id, {"attempts": 0})
        existing["attempts"] = existing.get("attempts", 0) + 1
        existing.update(error_info)
        existing["last_attempt_time"] = datetime.now(timezone.utc).isoformat()
        self.failed[item_id] = existing
        self.in_progress = None
        self.save()

    def get_pending(self) -> list:
        """Return list of items still to process."""
        return list(self.pending)

    def is_completed(self, item_id: str) -> bool:
        return item_id in self.completed

    def get_retryable_failures(self, max_attempts: int = 3) -> list:
        """Return failed items that haven't exceeded max attempts."""
        return [
            item_id for item_id, info in self.failed.items()
            if info.get("attempts", 0) < max_attempts
        ]

    # ------------------------------------------------------------------
    # Reporting
    # ------------------------------------------------------------------
    def get_progress_summary(self) -> str:
        total = len(self.completed) + len(self.failed) + len(self.pending)
        if self.in_progress:
            total += 1
        return (
            f"{len(self.completed)}/{total} complete, "
            f"{len(self.failed)} failed, "
            f"{len(self.pending)} pending"
        )

    def get_completion_pct(self) -> float:
        total = len(self.completed) + len(self.failed) + len(self.pending)
        if total == 0:
            return 0.0
        return len(self.completed) / total * 100


# ---------------------------------------------------------------------------
# CLI: python scripts/checkpoint.py --status
# ---------------------------------------------------------------------------
if __name__ == "__main__":
    if "--status" in sys.argv:
        for phase in ["generation", "validation", "evaluation"]:
            cp_file = CHECKPOINTS_DIR / f"{phase}_state.json"
            if cp_file.exists():
                mgr = CheckpointManager(phase)
                print(f"  {phase}: {mgr.get_progress_summary()}")
            else:
                print(f"  {phase}: No checkpoint (not started)")
    else:
        print("Usage: python scripts/checkpoint.py --status")
