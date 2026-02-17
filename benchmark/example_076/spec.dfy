module BufferOverflowExample {
    method SafeFunction(input: seq<char>) 
        requires |input| >= 0
        requires |input| <= 256
        ensures true
    {
        var buffer := new char[256];
        var len := if |input| > 255 then 255 else |input|;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if len < 256 {
            buffer[len] := '\0'; // Null-terminate
        }
    }
}
