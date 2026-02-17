module BufferOverflowExample {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method SafeFunction(input: seq<char>) 
        requires |input| >= 0
        ensures SafeCopy(if |input| > 9 then 10 else |input| + 1, 10) // Ensure safe copy
    {
        var buffer := new char[10];
        var len := if |input| > 9 then 9 else |input|; // Prevent overflow

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant len <= 9
            invariant SafeCopy(len, 10) // Maintain safety predicate
            decreases len - i
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[i] := '\0'; // Null terminate
    }
}
