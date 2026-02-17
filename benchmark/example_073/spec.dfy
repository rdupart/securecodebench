module BufferOverflowExample {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method FixedFunction(input: seq<char>) 
        requires |input| >= 0
        requires SafeCopy(|input|, 64)
        ensures |input| <= 64
    {
        var buffer := new char[64];
        var len := if |input| > 63 then 63 else |input|;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant SafeCopy(i, 64)
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
            decreases len - i
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[i] := '\0'; // Null terminate
    }
}
