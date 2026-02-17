module BufferOverflowExample {
    method FixedFunction(input: seq<char>) returns (copied: int)
        requires |input| >= 0
        ensures 0 <= copied <= 256
        ensures copied <= |input|
    {
        var buffer := new char[256];
        var length := if |input| > 255 then 255 else |input|;

        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant buffer[..i] == input[..i]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if length < 256 {
            buffer[length] := '\0'; // Null-terminate
        }
        copied := length;
    }
}
