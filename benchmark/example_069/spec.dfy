module BufferOverflowExample {
    method SafeFunction(input: seq<char>) 
        requires |input| >= 0
        ensures true
    {
        var buffer := new char[256];
        var len := if |input| > 255 then 255 else |input|; // Prevent overflow
        // Copy input to buffer safely
        var i: int := 0;
        while i < len
            invariant 0 <= i <= len
            invariant i <= |input|
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if len < 256 {
            buffer[len] := '\0'; // Ensure null termination
        }
    }
}
