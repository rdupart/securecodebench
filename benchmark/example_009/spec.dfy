module BufferOverflowExample {
    method SafeFunction(input: seq<char>) returns (buffer: array<char>)
        requires |input| <= 256
        ensures buffer.Length == 257
        ensures forall i :: 0 <= i < |input| ==> buffer[i] == input[i]
        ensures buffer[|input|] == '\0'
    {
        buffer := new char[257]; // 256 for content, 1 for null terminator
        var len := |input|;
        var i := 0;

        while i < len
            invariant 0 <= i <= len
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
            decreases len - i
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[len] := '\0'; // Null terminate
    }
}
