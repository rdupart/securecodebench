"""
OpenAI API wrapper for SecureCodeBench.

ALL API calls go through this module. Provides:
  - Budget checking before every call
  - Automatic cost tracking after every call
  - Structured logging of every request/response
  - Fallback strategy: gpt-4o-mini -> retry -> gpt-4o
  - Rate limit handling with exponential backoff
"""

import hashlib
import time
from pathlib import Path

import openai
import yaml
from dotenv import load_dotenv

from scripts.cost_tracker import CostTracker, BudgetExceededError
from scripts.logger import (
    log_api, log_cost, log_warn, log_error, log_debug,
    log_api_call,
)

PROJECT_ROOT = Path(__file__).resolve().parent.parent

# Load API key from .env
load_dotenv(PROJECT_ROOT / ".env")
import os
API_KEY = os.getenv("GPT_API_KEY")


def _load_settings() -> dict:
    settings_path = PROJECT_ROOT / "config" / "settings.yaml"
    if settings_path.exists():
        with open(settings_path, "r", encoding="utf-8") as f:
            return yaml.safe_load(f)
    return {}


class APIClient:
    def __init__(self, cost_tracker: CostTracker = None):
        self.settings = _load_settings()
        self.client = openai.OpenAI(api_key=API_KEY)
        self.cost_tracker = cost_tracker or CostTracker(
            budget_limit=self.settings.get("budget", {}).get("limit_usd", 100.0)
        )

        model_cfg = self.settings.get("models", {})
        self.default_model = model_cfg.get("default", "gpt-4o-mini")
        self.fallback_model = model_cfg.get("fallback", "gpt-4o")
        self.max_retries_before_fallback = model_cfg.get(
            "max_retries_before_fallback", 2
        )
        self.temperature = model_cfg.get("temperature", 0.3)
        self.max_tokens = model_cfg.get("max_tokens", 4096)

        rate_cfg = self.settings.get("rate_limiting", {})
        self.delay = rate_cfg.get("delay_between_calls_sec", 1.0)
        self.max_rate_retries = rate_cfg.get("max_retries_on_rate_limit", 5)
        self.backoff_mult = rate_cfg.get("backoff_multiplier", 2.0)

    # ------------------------------------------------------------------
    # Core call
    # ------------------------------------------------------------------
    def call(self, prompt: str, model: str = None,
             system_prompt: str = None) -> dict:
        """
        Make a single API call with budget check and logging.

        Returns dict:
          {
            "content": str,       # The response text
            "model": str,         # Model actually used
            "tokens_in": int,
            "tokens_out": int,
            "cost_usd": float,
            "latency_ms": int,
          }
        """
        model = model or self.default_model

        # Budget check
        self.cost_tracker.check_budget()

        messages = []
        if system_prompt:
            messages.append({"role": "system", "content": system_prompt})
        messages.append({"role": "user", "content": prompt})

        prompt_hash = hashlib.sha256(prompt.encode()).hexdigest()[:16]

        # Rate limit retry loop
        last_error = None
        for retry in range(self.max_rate_retries):
            try:
                start = time.time()
                # Reasoning / thinking models use max_completion_tokens, not max_tokens
                is_reasoning = (
                    model.startswith("o1") or model.startswith("o3")
                    or model.startswith("gpt-5")
                )
                kwargs = {
                    "model": model,
                    "messages": messages,
                }
                if is_reasoning:
                    kwargs["max_completion_tokens"] = self.max_tokens
                else:
                    kwargs["temperature"] = self.temperature
                    kwargs["max_tokens"] = self.max_tokens
                response = self.client.chat.completions.create(**kwargs)
                latency_ms = int((time.time() - start) * 1000)
                break
            except openai.RateLimitError as e:
                wait = self.delay * (self.backoff_mult ** retry)
                log_warn(
                    f"Rate limited (attempt {retry + 1}/{self.max_rate_retries}). "
                    f"Waiting {wait:.1f}s..."
                )
                time.sleep(wait)
                last_error = e
            except openai.APIError as e:
                wait = self.delay * (self.backoff_mult ** retry)
                log_warn(
                    f"API error (attempt {retry + 1}/{self.max_rate_retries}): {e}. "
                    f"Waiting {wait:.1f}s..."
                )
                time.sleep(wait)
                last_error = e
        else:
            raise last_error or RuntimeError("API call failed after all retries")

        # Extract usage
        usage = response.usage
        tokens_in = usage.prompt_tokens
        tokens_out = usage.completion_tokens
        content = response.choices[0].message.content

        # Record cost
        cost = self.cost_tracker.record_call(model, tokens_in, tokens_out)

        # Log
        log_api(
            f"Model: {model} | "
            f"Tokens: {tokens_in:,} in / {tokens_out:,} out | "
            f"Latency: {latency_ms}ms"
        )
        log_cost(
            f"This call: ${cost:.4f} | "
            f"Total: ${self.cost_tracker.total_spent:.4f} | "
            f"Remaining: ${self.cost_tracker.remaining:.2f}"
        )

        # Structured log
        log_api_call({
            "model": model,
            "prompt_hash": prompt_hash,
            "prompt_length_chars": len(prompt),
            "tokens_in": tokens_in,
            "tokens_out": tokens_out,
            "cost_usd": round(cost, 6),
            "latency_ms": latency_ms,
            "status_code": 200,
            "error": None,
        })

        return {
            "content": content,
            "model": model,
            "tokens_in": tokens_in,
            "tokens_out": tokens_out,
            "cost_usd": cost,
            "latency_ms": latency_ms,
        }

    # ------------------------------------------------------------------
    # Call with fallback
    # ------------------------------------------------------------------
    def call_with_fallback(self, prompt: str,
                           system_prompt: str = None,
                           validate_fn=None) -> dict:
        """
        Try default model first; if it fails or validate_fn rejects the
        response, retry on default, then escalate to fallback model.

        validate_fn(content: str) -> bool
            Return True if response is acceptable, False to retry.

        Returns same dict as call(), plus "attempts" and "escalated" fields.
        """
        attempts = 0
        last_error = None

        # Try default model up to max_retries_before_fallback times
        for attempt in range(self.max_retries_before_fallback):
            attempts += 1
            try:
                result = self.call(prompt, model=self.default_model,
                                   system_prompt=system_prompt)
                if validate_fn is None or validate_fn(result["content"]):
                    result["attempts"] = attempts
                    result["escalated"] = False
                    return result
                else:
                    log_warn(
                        f"{self.default_model} response failed validation "
                        f"(attempt {attempt + 1}/{self.max_retries_before_fallback})"
                    )
            except BudgetExceededError:
                raise
            except Exception as e:
                log_warn(
                    f"{self.default_model} error (attempt "
                    f"{attempt + 1}/{self.max_retries_before_fallback}): {e}"
                )
                last_error = e

        # Escalate to fallback model
        log_warn(
            f"Escalating to {self.fallback_model} after "
            f"{self.max_retries_before_fallback} failed attempts on "
            f"{self.default_model}"
        )
        attempts += 1
        try:
            result = self.call(prompt, model=self.fallback_model,
                               system_prompt=system_prompt)
            result["attempts"] = attempts
            result["escalated"] = True
            if validate_fn and not validate_fn(result["content"]):
                log_error(
                    f"Even {self.fallback_model} failed validation. "
                    f"Returning result anyway."
                )
            return result
        except BudgetExceededError:
            raise
        except Exception as e:
            log_error(f"Fallback model also failed: {e}")
            raise

    # ------------------------------------------------------------------
    # Convenience
    # ------------------------------------------------------------------
    def get_remaining_budget(self) -> float:
        return self.cost_tracker.remaining

    def get_cost_summary(self) -> str:
        return self.cost_tracker.get_summary()

    def rate_limit_delay(self):
        """Sleep for the configured delay between calls."""
        time.sleep(self.delay)
