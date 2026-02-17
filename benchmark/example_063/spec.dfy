module BufferOverflowExample {
    method SafeFunction(input: seq<char>) 
        requires |input| >= 0
        ensures true
    {
        var buffer := new char[256];
        var len := |input|;
        if len > 255 {
            len := 255; // Prevent overflow
        }
        // Copy input to buffer
        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant len <= 256
            invariant 0 <= i < buffer.Length
            decreases len - i
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if i < buffer.Length {
            buffer[i] := '\0'; // Null-terminate
        }
    }
}
