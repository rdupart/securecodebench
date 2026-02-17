module BufferOverflowExample {
    method FixedFunction(input: seq<char>) 
        requires |input| <= 255
        ensures true
    {
        var buffer := new char[256];
        var length := |input|;

        // Copy input to buffer safely
        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant i <= 256
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        // Null-terminate
        buffer[i] := '\0';
    }
}
