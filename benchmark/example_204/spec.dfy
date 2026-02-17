module BufferOverflowExample {
    predicate SafeCopy(input_len: int, buf_size: int) {
        0 <= input_len <= buf_size
    }

    method SafeFunction(input: seq<char>) 
        requires |input| >= 0
        requires SafeCopy(|input|, 64)
        ensures 0 <= |input| <= 64
    {
        var buffer := new char[64];
        var len := if |input| > 63 then 63 else |input|;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if len < 64 {
            buffer[len] := '\0'; // Null-terminate
        }
    }
}
