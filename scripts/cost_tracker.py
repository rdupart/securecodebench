"""
Budget tracking for SecureCodeBench.

Tracks every API call's cost, enforces the $100 budget limit, and generates
human-readable reports. State is persisted to logs/cost_tracker.json after
every single call (crash-safe).
"""

import json
import os
import sys
from datetime import datetime, timezone
from pathlib import Path

from scripts.logger import get_logger, log_cost, log_warn, log_error

PROJECT_ROOT = Path(__file__).resolve().parent.parent
LOGS_DIR = PROJECT_ROOT / "logs"
COST_TRACKER_PATH = LOGS_DIR / "cost_tracker.json"
BUDGET_REPORT_PATH = LOGS_DIR / "budget_report.txt"


# Pricing per 1M tokens (as of early 2026)
MODEL_PRICING = {
    "gpt-4o-mini": {"input": 0.15, "output": 0.60},
    "gpt-4o":      {"input": 2.50, "output": 10.00},
    "o3-mini":     {"input": 1.10, "output": 4.40},
    "o3":          {"input": 2.00, "output": 8.00},
    "o1":          {"input": 15.00, "output": 60.00},
    "gpt-5.2":     {"input": 1.75, "output": 14.00},
}


class BudgetExceededError(Exception):
    """Raised when the budget would be exceeded by a new call."""
    pass


class CostTracker:
    def __init__(self, budget_limit: float = 100.0,
                 tracker_path: str = None):
        self.budget_limit = budget_limit
        self.tracker_path = Path(tracker_path) if tracker_path else COST_TRACKER_PATH
        self.tracker_path.parent.mkdir(parents=True, exist_ok=True)
        self._load()

    # ------------------------------------------------------------------
    # Persistence
    # ------------------------------------------------------------------
    def _load(self):
        """Load existing tracker or initialize fresh."""
        if self.tracker_path.exists():
            with open(self.tracker_path, "r", encoding="utf-8") as f:
                data = json.load(f)
            self.total_spent = data.get("total_spent_usd", 0.0)
            self.total_api_calls = data.get("total_api_calls", 0)
            self.calls_by_model = data.get("calls_by_model", {})
            self.warnings_triggered = data.get("warnings_triggered",
                                                [False, False, False, False])
            self.warning_thresholds = data.get("warning_thresholds",
                                                [50, 75, 90, 95])
        else:
            self.total_spent = 0.0
            self.total_api_calls = 0
            self.calls_by_model = {}
            self.warning_thresholds = [50, 75, 90, 95]
            self.warnings_triggered = [False] * len(self.warning_thresholds)
            self._save()

    def _save(self):
        """Atomic write: write to .tmp then rename."""
        data = {
            "budget_limit_usd": self.budget_limit,
            "total_spent_usd": round(self.total_spent, 6),
            "remaining_usd": round(self.budget_limit - self.total_spent, 6),
            "warning_thresholds": self.warning_thresholds,
            "warnings_triggered": self.warnings_triggered,
            "total_api_calls": self.total_api_calls,
            "calls_by_model": self.calls_by_model,
            "last_updated": datetime.now(timezone.utc).isoformat(),
        }
        tmp_path = self.tracker_path.with_suffix(".tmp")
        with open(tmp_path, "w", encoding="utf-8") as f:
            json.dump(data, f, indent=2)
        os.replace(tmp_path, self.tracker_path)

    # ------------------------------------------------------------------
    # Core
    # ------------------------------------------------------------------
    def calculate_cost(self, model: str, tokens_in: int,
                       tokens_out: int) -> float:
        """Calculate USD cost for a single API call."""
        pricing = MODEL_PRICING.get(model)
        if pricing is None:
            log_warn(f"Unknown model '{model}', using gpt-4o pricing as fallback")
            pricing = MODEL_PRICING["gpt-4o"]
        cost = (tokens_in * pricing["input"] / 1_000_000 +
                tokens_out * pricing["output"] / 1_000_000)
        return cost

    def check_budget(self, estimated_cost: float = 0.05) -> bool:
        """
        Check if we can afford another call.
        Returns True if OK, raises BudgetExceededError if not.
        """
        remaining = self.budget_limit - self.total_spent
        hard_stop = self.budget_limit * 0.95  # 95% = hard stop

        if self.total_spent >= hard_stop:
            raise BudgetExceededError(
                f"HARD STOP: Spent ${self.total_spent:.2f} of "
                f"${self.budget_limit:.2f} budget "
                f"(${remaining:.2f} remaining, below 5% safety margin)"
            )

        if self.total_spent + estimated_cost > self.budget_limit:
            raise BudgetExceededError(
                f"Next call (~${estimated_cost:.4f}) would exceed budget. "
                f"Spent: ${self.total_spent:.2f}, "
                f"Remaining: ${remaining:.2f}"
            )

        return True

    def record_call(self, model: str, tokens_in: int,
                    tokens_out: int) -> float:
        """
        Record a completed API call. Updates totals and saves to disk.
        Returns the cost of this call.
        """
        cost = self.calculate_cost(model, tokens_in, tokens_out)
        self.total_spent += cost
        self.total_api_calls += 1

        if model not in self.calls_by_model:
            self.calls_by_model[model] = {"count": 0, "total_cost": 0.0}
        self.calls_by_model[model]["count"] += 1
        self.calls_by_model[model]["total_cost"] = round(
            self.calls_by_model[model]["total_cost"] + cost, 6
        )

        # Check warning thresholds
        for i, threshold in enumerate(self.warning_thresholds):
            if not self.warnings_triggered[i] and self.total_spent >= threshold:
                self.warnings_triggered[i] = True
                log_warn(
                    f"BUDGET WARNING: Spent ${self.total_spent:.2f} "
                    f"(crossed ${threshold} threshold). "
                    f"Remaining: ${self.budget_limit - self.total_spent:.2f}"
                )

        self._save()
        return cost

    # ------------------------------------------------------------------
    # Reporting
    # ------------------------------------------------------------------
    @property
    def remaining(self) -> float:
        return self.budget_limit - self.total_spent

    def get_summary(self) -> str:
        """Return a short one-line summary."""
        return (
            f"Budget: ${self.total_spent:.2f} / ${self.budget_limit:.2f} "
            f"({self.total_spent / self.budget_limit * 100:.1f}%) | "
            f"{self.total_api_calls} calls"
        )

    def generate_report(self) -> str:
        """Generate a full human-readable budget report and save to file."""
        pct = (self.total_spent / self.budget_limit * 100) if self.budget_limit else 0
        remaining = self.budget_limit - self.total_spent

        lines = [
            "",
            "+" + "=" * 48 + "+",
            "|    SecureCodeBench Budget Report" + " " * 15 + "|",
            "+" + "=" * 48 + "+",
            f"|  Budget:      ${self.budget_limit:>8.2f}" + " " * 24 + "|",
            f"|  Spent:       ${self.total_spent:>8.4f}" + " " * 22 + "|",
            f"|  Remaining:   ${remaining:>8.4f}" + " " * 22 + "|",
            f"|  Usage:       {pct:>7.1f}%" + " " * 24 + "|",
            "+" + "-" * 48 + "+",
            f"|  API Calls:   {self.total_api_calls:>6}" + " " * 24 + "|",
        ]

        for model, stats in self.calls_by_model.items():
            line = f"|  {model}: {stats['count']} calls (${stats['total_cost']:.4f})"
            lines.append(line + " " * max(1, 50 - len(line) - 1) + "|")

        lines.append("+" + "=" * 48 + "+")
        report = "\n".join(lines)

        # Save to file
        BUDGET_REPORT_PATH.parent.mkdir(parents=True, exist_ok=True)
        with open(BUDGET_REPORT_PATH, "w", encoding="utf-8") as f:
            f.write(report)

        return report


# ---------------------------------------------------------------------------
# CLI: python scripts/cost_tracker.py --report
# ---------------------------------------------------------------------------
if __name__ == "__main__":
    tracker = CostTracker()
    if "--report" in sys.argv:
        print(tracker.generate_report())
    else:
        print(tracker.get_summary())
