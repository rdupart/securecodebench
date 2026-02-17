module RegexVulnerability {
    method ExecuteRegex(pattern: seq<char>) returns (result: bool)
        requires |pattern| > 0
        ensures result == !ContainsSubroutineCall(pattern)
    {
        result := !ContainsSubroutineCall(pattern);
    }

    predicate ContainsSubroutineCall(pattern: seq<char>) {
        // Check for the presence of the subroutine call pattern "(?"
        exists i :: 0 <= i < |pattern| - 1 && pattern[i] == '(' && pattern[i + 1] == '?'
    }
}
