module BufferOverflowExample {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method SafeFunction(input: seq<char>) 
        requires |input| >= 0
        requires SafeCopy(|input|, 256)
        ensures true
    {
        var buffer := new char[256];
        var length := if |input| > 255 then 255 else |input|;

        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant SafeCopy(length, 256)
            decreases length - i
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if i < 256 {
            buffer[i] := '\0'; // Null terminate
        }
    }
}
