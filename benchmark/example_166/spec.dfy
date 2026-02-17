module StringRead {
    method ReadString(input: seq<char>) returns (buffer: array<char>)
        requires |input| >= 0
        ensures buffer.Length == |input| + 1
        ensures forall i :: 0 <= i < |input| ==> buffer[i] == input[i]
        ensures buffer[|input|] == '\0'
    {
        var len := |input|;
        // Check for integer overflow
        if len >= 0 && len + 1 > len {
            buffer := new char[len + 1];
            // Safe copy after overflow check
            var i := 0;
            while i < len
                invariant 0 <= i <= len
                invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
            {
                buffer[i] := input[i];
                i := i + 1;
            }
            buffer[len] := '\0'; // Null-terminate
        } else {
            // Handle error by returning an empty buffer
            buffer := new char[0];
        }
    }
}
