module BufferOverflowExample {
    method SafeFunction(input: seq<char>) returns (buffer: array<char>)
        requires |input| >= 0
        ensures buffer.Length == 64
        ensures forall i :: 0 <= i < |input| && i < 63 ==> buffer[i] == input[i]
        ensures buffer[if |input| > 63 then 63 else |input|] == '\0'
    {
        buffer := new char[64];
        var len := if |input| > 63 then 63 else |input|;

        // Copy input to buffer safely
        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[len] := '\0'; // Null-terminate
    }
}
