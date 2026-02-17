module BufferOverflowExample {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method ProcessFormData(input: seq<char>) returns (copied: int)
        requires |input| >= 0
        ensures 0 <= copied <= 256
        ensures copied <= |input|
    {
        var buffer := new char[256];
        var length := if |input| < 256 then |input| else 256;
        copied := length;
        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant SafeCopy(i, 256)
            decreases length - i
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        // Ensure null termination
        if copied < 256 {
            buffer[copied] := '\0';
        }
    }
}
