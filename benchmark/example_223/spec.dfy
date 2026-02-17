module AudioEffects {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method ProcessAudioEffects(input: seq<int>) 
        requires |input| <= 256
        ensures true
    {
        var buffer := new int[256];
        var copied := 0;

        // Determine how much to copy based on the input length
        if |input| < 256 {
            copied := |input|;
        } else {
            copied := 256;
        }

        // Copy input to buffer
        var i := 0;
        while i < copied 
            invariant 0 <= i <= copied
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }

        // Null-terminate buffer if input is smaller than buffer size
        if |input| < 256 {
            buffer[copied] := 0;
        }
    }
}
