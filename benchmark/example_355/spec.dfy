module ProcessInput {
    method ProcessInput(input: seq<char>) 
        requires |input| > 0
        requires input[0] != '\0'
        ensures true // Security property: no out-of-bounds access
    {
        var buffer := new char[10];
        // Copy input to buffer safely
        var len := if |input| < 10 then |input| else 9;
        var i: int := 0;
        while i < len
            invariant 0 <= i <= len
            invariant i <= |input|
            invariant i <= buffer.Length
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[len] := '\0'; // Ensure null termination
    }
}
