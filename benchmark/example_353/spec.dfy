module BufferOverflowExample {
    method ProcessRequest(input: seq<char>)
        requires |input| >= 0
        requires |input| <= 256
        ensures |input| <= 256
    {
        var buffer := new char[256];
        var len := if |input| > 255 then 255 else |input|;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant len <= 256
            invariant 0 <= len <= 256
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if i < 256 {
            buffer[i] := '\0'; // Ensure null termination
        }
    }
}
