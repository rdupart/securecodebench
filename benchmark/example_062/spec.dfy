module BufferOverflowExample {
    method SafeFunction(input: seq<char>) 
        requires |input| >= 0
        ensures true
    {
        var buffer := new char[64];
        var len := |input|;

        // Ensure we do not exceed buffer length
        if len > 63 {
            len := 63;
        }
        // Copy input to buffer
        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant len <= 64
            invariant 0 <= i < buffer.Length
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if len < 64 {
            buffer[len] := '\0'; // Null-terminate
        }
    }
}
