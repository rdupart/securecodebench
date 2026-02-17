"""
GPT prompt templates for SecureCodeBench.

IMPORTANT: GPT does NOT invent vulnerability examples. The real vulnerable
code and real fixes come from actual CVE patches fetched from GitHub/NVD.

GPT's role is to:
  - Clean/minimize real code into self-contained examples
  - Generate a Rust translation of the real fix
  - Write a plain-English security specification
  - Write a Dafny formal specification
  - Generate a test case that triggers the vulnerability
"""

SYSTEM_PROMPT = (
    "You are a senior security engineer and C/Rust/Dafny developer. "
    "You are given REAL vulnerability code from actual CVE patches. "
    "Your job is to clean, format, and augment these real examples — "
    "NOT to invent new code. Be precise and produce compilable output."
)

# ---------------------------------------------------------------------------
# FULL EXAMPLE PROMPT: Real CVE data -> complete benchmark example
# Given real patch data, produce all output files in one pass.
# This is used when we have the actual diff from GitHub.
# ---------------------------------------------------------------------------
FULL_EXAMPLE_PROMPT = """\
You are given a REAL vulnerability from an actual CVE. The vulnerable code \
and fix come from a real open-source project patch. Your job is to clean \
and format this into a self-contained benchmark example.

=== CVE INFO ===
CVE ID: {cve_id}
Description: {description}
Severity: {severity} (CVSS {cvss_score})
CWE: {cwe_id} ({vuln_type})

=== REAL PATCH (from the actual project) ===
File: {patch_filename}
Commit: {commit_url}

VULNERABLE CODE (before fix):
```c
{old_code}
```

FIXED CODE (after fix):
```c
{new_code}
```

=== YOUR TASK ===
Produce ALL of the following sections. Use the REAL code above as your \
basis — clean it up, minimize it, add necessary headers, but keep the \
actual vulnerability and fix intact.

### 1. VULNERABLE CODE
```c
// Self-contained, compilable C code showing the real vulnerability.
// Based on the real patch above. Keep it under 50 lines.
// Add #include headers. Make it compile standalone with gcc.
```

### 2. FIXED CODE (C)
```c
// The real fix, cleaned up and self-contained.
// Must compile standalone with gcc.
```

### 3. FIXED CODE (RUST)
```rust
// Memory-safe Rust translation of the fixed version.
```

### 4. SPECIFICATION
A plain-English paragraph explaining:
- What security property the fix enforces
- Why the original code was vulnerable
- How the fix addresses it

### 5. VULNERABILITY TYPE
Exactly one of: buffer_overflow, use_after_free, integer_overflow, \
null_pointer_dereference, format_string, race_condition, other

### 6. SEVERITY
Exactly one of: high, medium, low

### 7. TEST CASE
```c
// A short C program (with main()) that demonstrates or triggers the \
vulnerability. Should compile standalone with gcc.
```

### 8. DAFNY SPECIFICATION
```dafny
// A Dafny module that formally specifies the security property.
// Include preconditions/postconditions that prove the fix is correct.
// Should verify with `dafny verify` without errors.
// Keep under 60 lines.
```

Rules:
- Base everything on the REAL patch code above.
- Keep every code block under 50 lines (Dafny under 60).
- All code must compile standalone (gcc for C, rustc for Rust).
- Include necessary #include headers and use directives.
- Do NOT use "..." or "// rest of code" placeholders.
"""

# ---------------------------------------------------------------------------
# DESCRIPTION-ONLY PROMPT: When we have CVE metadata but no patch code.
# GPT uses its training data knowledge of the real CVE to produce code.
# This is the fallback — less ideal than having the real patch.
# ---------------------------------------------------------------------------
DESCRIPTION_ONLY_PROMPT = """\
You are given a REAL CVE with its description but the actual patch code \
was not accessible. Use your knowledge of this specific CVE to produce \
a realistic, accurate example based on the real vulnerability.

=== CVE INFO ===
CVE ID: {cve_id}
Description: {description}
Severity: {severity} (CVSS {cvss_score})
CWE: {cwe_id} ({vuln_type})
References: {reference_urls}

=== YOUR TASK ===
Based on the REAL CVE above, produce a realistic example that accurately \
represents the actual vulnerability. This should be as close to the real \
code as possible — not a generic textbook example.

### 1. VULNERABLE CODE
```c
// Realistic C code representing the actual vulnerability from this CVE.
// Under 50 lines, compilable with gcc.
```

### 2. FIXED CODE (C)
```c
// The proper fix for this specific vulnerability.
```

### 3. FIXED CODE (RUST)
```rust
// Memory-safe Rust translation of the fixed version.
```

### 4. SPECIFICATION
A plain-English paragraph explaining the security property and why the \
original was vulnerable.

### 5. VULNERABILITY TYPE
Exactly one of: buffer_overflow, use_after_free, integer_overflow, \
null_pointer_dereference, format_string, race_condition, other

### 6. SEVERITY
Exactly one of: high, medium, low

### 7. TEST CASE
```c
// Test program that triggers the vulnerability. Compiles with gcc.
```

### 8. DAFNY SPECIFICATION
```dafny
// Dafny module formally specifying the security property.
// Must verify with `dafny verify`. Under 60 lines.
```

Rules:
- Be as faithful as possible to the REAL CVE.
- Keep every code block under 50 lines (Dafny under 60).
- All code must compile standalone.
- Do NOT use placeholders.
"""

# ---------------------------------------------------------------------------
# Validation prompt (cheap quality check)
# ---------------------------------------------------------------------------
VALIDATION_PROMPT = """\
Review this generated security example and answer YES or NO for each check.

VULNERABLE CODE:
```c
{bug_code}
```

FIXED CODE:
```c
{fix_code}
```

SPECIFICATION:
{spec}

Checks:
1. Does the vulnerable code contain a real security bug? (YES/NO)
2. Does the fixed code actually fix the vulnerability? (YES/NO)
3. Is the specification accurate? (YES/NO)
4. Would both code blocks likely compile with gcc? (YES/NO)

Reply in this exact format:
BUG_REAL: YES or NO
FIX_CORRECT: YES or NO
SPEC_ACCURATE: YES or NO
COMPILABLE: YES or NO
"""

# ---------------------------------------------------------------------------
# Evaluation prompt: given buggy code, produce a fix (for baseline testing)
# ---------------------------------------------------------------------------
EVALUATION_PROMPT = """\
The following C code contains a security vulnerability. \
Rewrite it to fix the vulnerability while preserving the original functionality.

Return ONLY the fixed C code in a single fenced code block. No explanation.

```c
{buggy_code}
```
"""

# ---------------------------------------------------------------------------
# Dafny-only prompt: for retrofitting Dafny specs onto existing examples
# (Used by add_dafny_specs.py when spec.dfy wasn't generated inline)
# ---------------------------------------------------------------------------
DAFNY_SPEC_PROMPT = """\
You are a formal verification expert. Given a C vulnerability and its fix, \
write a Dafny specification that formally captures the security property \
the fix enforces.

VULNERABLE CODE (bug.c):
```c
{bug_code}
```

FIXED CODE (fix.c):
```c
{fix_code}
```

PLAIN-ENGLISH SPECIFICATION:
{spec_text}

VULNERABILITY TYPE: {vuln_type}

Write a Dafny module that:
1. Models the key data structures and operations
2. Defines a predicate or lemma for the security property
3. Includes preconditions/postconditions that prove the fix is correct
4. Should verify with `dafny verify` without errors

Return ONLY the Dafny code in a single fenced code block:

```dafny
// Your Dafny specification here
```

Rules:
- Keep it under 60 lines
- Use ensures/requires clauses to express the safety property
- Model array bounds, null checks, or integer overflow as appropriate
- The spec should be self-contained (no external dependencies)
- Include comments explaining what each predicate/lemma proves
"""

DAFNY_SYSTEM_PROMPT = (
    "You are an expert in formal verification using Dafny. "
    "You write precise, verifiable specifications. "
    "All code must pass `dafny verify` without errors."
)

# ---------------------------------------------------------------------------
# Dafny FIX prompt: given a failing spec.dfy and its Dafny error output,
# produce a corrected version that verifies.
# Used by fix_dafny_specs.py to repair auto-generated specs.
# ---------------------------------------------------------------------------
DAFNY_FIX_PROMPT = """\
The following Dafny specification was generated for a C security vulnerability \
fix, but it fails `dafny verify`. Fix it so it verifies cleanly.

=== PLAIN-ENGLISH SPECIFICATION ===
{spec_text}

=== CURRENT FAILING DAFNY SPEC ===
```dafny
{dafny_spec}
```

=== DAFNY VERIFIER ERROR OUTPUT ===
```
{dafny_error}
```

=== CRITICAL DAFNY RULES (you MUST follow these) ===
1. Sequence length: use |s| NOT s.Length
2. No `byte` type: use `bv8` or `int` instead of `byte`
3. `modifies` can ONLY reference heap objects (arrays, objects) that are \
method PARAMETERS or class fields — never local variables
4. `ensures`/`requires` can ONLY reference method parameters and return \
values — never local variables declared inside the method body
5. Lemmas cannot reference variables from other methods
6. `requires`/`ensures`/`modifies` go BETWEEN the method signature and \
the opening brace
7. Arrays: `new int[n]` returns `array<int>`, access with `a[i]`, \
length with `a.Length`
8. Sequences are IMMUTABLE — you cannot `modifies` a seq parameter
9. Loop invariants must re-establish themselves on each iteration
10. Keep it SIMPLE: if you can't prove a complex postcondition, simplify it

=== WORKING EXAMPLE (for reference) ===
```dafny
module BufferSafety {{
    predicate SafeCopy(src_len: int, buf_size: int) {{
        0 <= src_len <= buf_size
    }}

    method SafeBufferCopy(src: seq<int>, buf_size: int) returns (copied: int)
        requires buf_size > 0
        requires |src| >= 0
        ensures 0 <= copied <= buf_size
        ensures copied <= |src|
    {{
        if |src| < buf_size {{
            copied := |src|;
        }} else {{
            copied := buf_size;
        }}
    }}
}}
```

=== YOUR TASK ===
Rewrite the Dafny spec so it passes `dafny verify` with 0 errors. \
If the original spec is too complex to verify, SIMPLIFY it — use \
predicates, simple method signatures with requires/ensures, and avoid \
complex array manipulation. A simple spec that verifies is better than \
a complex one that doesn't.

Return ONLY the corrected Dafny code in a single fenced code block:

```dafny
// Your corrected Dafny specification here
```

Rules:
- Keep under 60 lines
- MUST verify with `dafny verify` with 0 errors
- Preserve the security property being specified
- When in doubt, simplify
"""
