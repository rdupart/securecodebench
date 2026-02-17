module BufferOverflowExample {
    method ProcessRequest(input: seq<char>) 
        requires |input| >= 0
        ensures true
    {
        var buffer := new char[256];
        var len := if |input| < 256 then |input| else 255;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant i <= 255
            decreases len - i
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[i] := '\0'; // Null-terminate
    }
}
