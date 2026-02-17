module BufferOverflowExample {
    method SafeFunction(input: seq<char>) returns (buffer: array<char>)
        requires |input| <= 256
        ensures buffer.Length == 256
        ensures forall i :: 0 <= i < |input| ==> buffer[i] == input[i]
        ensures |input| < 256 ==> buffer[|input|] == '\0'
    {
        buffer := new char[256];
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
        if i < 256 {
            buffer[i] := '\0'; // Ensure null-termination
        }
    }
}
