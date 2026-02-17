module BufferOverflowExample {
    method SafeFunction(input: seq<char>) returns (copied: int)
        requires 0 <= |input| <= 256
        ensures 0 <= copied <= 256
        ensures copied <= |input|
    {
        var buffer := new char[256];
        var len := if |input| > 255 then 255 else |input|;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant len <= 256
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[len] := '\0'; // Null-terminate
        copied := len;
    }
}
