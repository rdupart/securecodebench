module BufferOverflowExample {
    method SafeFunction(input: seq<char>) returns (buffer: array<char>)
        requires |input| >= 0
        ensures buffer.Length == 65 // 64 for data + 1 for null-termination
        ensures forall i :: 0 <= i < |input| && i < 64 ==> buffer[i] == input[i]
        ensures buffer[if |input| > 64 then 64 else |input|] == '\0'
    {
        buffer := new char[65]; // Allocate buffer with space for null-termination
        var length := if |input| > 64 then 64 else |input|;

        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
            decreases length - i
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[length] := '\0'; // Null-terminate the buffer
    }
}
