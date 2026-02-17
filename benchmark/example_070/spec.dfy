module BufferOverflowExample {
    method SafeFunction(input: seq<char>) 
        requires 0 <= |input| <= 256
        ensures true // No specific postcondition needed for this example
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
        if i < 256 {
            buffer[i] := '\0'; // Null-terminate
        }
    }
}
