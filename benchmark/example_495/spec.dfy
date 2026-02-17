module BufferOverflowExample {
    method FixedFunction(input: seq<char>) 
        requires |input| >= 0
        ensures true
    {
        var buffer := new char[256];
        var len := if |input| > 255 then 255 else |input|;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant i <= buffer.Length
            decreases len - i
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if i < buffer.Length {
            buffer[i] := '\0'; // Ensure null termination
        }
    }
}
