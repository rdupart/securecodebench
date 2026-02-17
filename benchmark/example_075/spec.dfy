module BufferOverflowExample {
    method SafeFunction(input: seq<char>) returns (copied: int)
        requires |input| >= 0
        ensures 0 <= copied <= 64
        ensures copied <= |input|
    {
        var buffer := new char[64];
        var len := if |input| < 64 then |input| else 64;
        copied := len;
        
        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant i <= 64
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        
        // Ensure the buffer is null-terminated
        if len < 64 {
            buffer[len] := '\0';
        }
    }
}
