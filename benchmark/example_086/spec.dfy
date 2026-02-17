module BufferOverflowExample {
    method SafeFunction(input: seq<char>) 
        requires |input| >= 0
        ensures true
    {
        var buffer := new char[64];
        var length := |input|;

        // Limit the length to prevent overflow
        if length > 63 {
            length := 63;
        }
        
        // Copy input to buffer safely
        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant length <= 63
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
            decreases length - i
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        
        // Null-terminate if there's space
        if i < 64 {
            buffer[i] := '\0';
        }
    }
}
