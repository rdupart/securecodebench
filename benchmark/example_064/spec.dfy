module BufferOverflowExample {
    method Main(input: seq<char>) 
        requires |input| >= 0
        ensures forall j :: 0 <= j < |input| && j < 255 ==> input[j] == input[j]
    {
        var buffer := new char[256];
        var length := |input|;

        // Ensure length does not exceed buffer size
        if length > 255 {
            length := 255;
        }

        // Copy input to buffer
        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }

        // Null-terminate the buffer
        if length < 256 {
            buffer[length] := '\0';
        }
    }
}
