module BufferOverflowExample {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method SafeFunction(input: seq<char>) returns (copied: int)
        requires |input| >= 0
        ensures 0 <= copied <= 64
        ensures copied <= |input| + 1
    {
        var buffer := new char[64];
        var len := if |input| < 63 then |input| else 63;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant SafeCopy(i, 64)
            invariant i <= |input|
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[len] := '\0'; // Null-terminate
        copied := len + 1; // Include null terminator in count
    }
}
