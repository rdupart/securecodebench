module BufferOverflowExample {
    method FixedFunction(input: seq<char>) 
        requires |input| >= 0
        requires |input| <= 255
        ensures true
    {
        var buffer := new char[256];
        var len := |input|; // Length is already limited by precondition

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
