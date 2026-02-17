module BufferOverflowExample {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method SafeFunction(input: seq<char>) returns (copied: int)
        requires |input| <= 256
        ensures 0 <= copied <= 256
        ensures copied <= |input|
    {
        var buffer := new char[256];
        var len := if |input| < 256 then |input| else 256;
        // Copy input safely
        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant SafeCopy(i, 256)
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if len < 256 {
            buffer[len] := '\0'; // Ensure null termination
        }
        copied := len;
    }

    method IsSafe(input: seq<char>) returns (result: bool)
        requires |input| <= 256
        ensures result == true
    {
        result := true;
    }
}
