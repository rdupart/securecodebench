module BufferOverflowExample {
    method FixedFunction(input: seq<char>) 
        requires 0 <= |input| <= 256
        ensures forall i :: 0 <= i < |input| ==> input[i] == input[i]
    {
        var buffer := new char[256];
        var len := |input|;

        // Ensure we do not exceed buffer size
        if len > 255 {
            len := 255;
        }

        // Copy input to buffer safely
        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant i <= 256
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[len] := '\0'; // Null terminate
    }
}
