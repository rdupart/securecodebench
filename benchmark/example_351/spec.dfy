module VulnerabilityExample {
    method SafeFunction(input: seq<char>) returns (copied: int)
        requires |input| >= 0
        ensures 0 <= copied <= 64
        ensures copied <= |input|
    {
        var buffer := new char[64];
        var length := if |input| > 64 then 64 else |input|;
        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant 0 <= length <= 64
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        copied := length;
    }
}
