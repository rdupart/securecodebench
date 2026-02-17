module ImageProcessing {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method ProcessImage(input: seq<char>) 
        requires |input| >= 0
        requires |input| <= 256
        ensures SafeCopy(|input|, 256)
    {
        var buffer := new char[256];
        var len := |input|;

        // Limit the length to prevent overflow
        if len > 255 {
            len := 255;
        }

        // Copy input to buffer safely
        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant len <= 255
            invariant SafeCopy(i, 256)
        {
            buffer[i] := input[i];
            i := i + 1;
        }

        // Null terminate if there is space
        if i < 256 {
            buffer[i] := '\0';
        }
    }
}
