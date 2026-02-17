module BufferOverflowExample {
    method FixedFunction(input: seq<char>) 
        requires |input| >= 0
        ensures forall i :: 0 <= i < |input| ==> input[i] == input[i]
    {
        var buffer := new char[64];
        var len := |input|;
        if len > 63 {
            len := 63; // Limit to prevent overflow
        }
        // Copy input to buffer safely
        var i := 0;
        while i < len
            decreases len - i
            invariant 0 <= i <= len
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if i < 64 {
            buffer[i] := '\0'; // Ensure null termination
        }
    }
}
