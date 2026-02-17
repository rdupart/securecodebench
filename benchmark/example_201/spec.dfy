module BufferOverflow {
    method FixedFunction(input: seq<char>) 
        requires |input| >= 0
        requires |input| <= 64
        ensures |input| <= 64
    {
        var buffer := new char[64];
        var len := if |input| > 63 then 63 else |input|;
        
        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant len <= 63
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if i < 64 {
            buffer[i] := '\0'; // Null-terminate
        }
    }
}
