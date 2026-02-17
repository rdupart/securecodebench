module BufferOverflowExample {
    method SafeFunction(input: seq<char>) 
        requires |input| >= 0
        ensures true
    {
        var buffer := new char[256];
        var length := if |input| > 255 then 255 else |input|;

        // Copy input to buffer safely
        var i: int := 0;
        while i < length
            invariant 0 <= i <= length
            invariant length <= 256
            invariant buffer[..i] == input[..i]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if length < 256 {
            buffer[length] := '\0'; // Null terminate
        }
    }
}
