module BufferOverflowExample {
    predicate SafeCopy(input_len: int, buf_size: int) {
        0 <= input_len <= buf_size
    }

    method FixedFunction(input: seq<char>) returns (copied: int)
        requires |input| >= 0
        requires |input| <= 256
        ensures 0 <= copied <= 256
        ensures copied <= |input|
    {
        var buffer := new char[256];
        var length := if |input| < 256 then |input| else 256;

        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant buffer[..i] == input[..i]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        copied := length;
    }
}
