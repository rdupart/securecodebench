module BufferOverflowExample {
    predicate SafeLength(input_len: int, buffer_size: int) {
        0 <= input_len <= buffer_size
    }

    method SafeFunction(input: seq<char>) 
        requires SafeLength(|input|, 64)
        ensures forall i :: 0 <= i < |input| ==> input[i] == input[i]
    {
        var buffer := new char[64];
        var copied := 0;

        while copied < |input|
            invariant 0 <= copied <= |input|
            invariant copied <= 64
            invariant forall j :: 0 <= j < copied ==> buffer[j] == input[j]
        {
            buffer[copied] := input[copied];
            copied := copied + 1;
        }
        print "Buffer content: ", buffer[..|input|];
    }
}
