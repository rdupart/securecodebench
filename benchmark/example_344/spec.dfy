module BufferOverflowExample {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method SafeFunction(input: seq<char>) returns (copied: int)
        requires |input| >= 0
        ensures SafeCopy(copied, 64)
        ensures copied <= |input|
    {
        var bufferSize := 64;
        if |input| < bufferSize {
            copied := |input|;
        } else {
            copied := bufferSize;
        }
    }
}
