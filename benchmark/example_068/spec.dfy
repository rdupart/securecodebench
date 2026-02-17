module BufferOverflowExample {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method SafeFunction(input: seq<char>) 
        requires |input| >= 0
        requires SafeCopy(|input|, 256)
        ensures |input| <= 256
    {
        var buffer := new char[256];
        var len := if |input| > 255 then 255 else |input|;

        // Copy input to buffer safely
        var i: int := 0;
        while i < len
            invariant 0 <= i <= len
            invariant SafeCopy(i, 256)
            invariant i <= |input|
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[len] := '\0'; // Ensure null termination

        // Print buffer content (for demonstration purposes)
        print("Buffer content: ", buffer[..len + 1]);
    }
}
