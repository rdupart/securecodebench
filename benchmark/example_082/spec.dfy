module MPEG4BufferOverflow {
    method ProcessMPEG4Data(data: seq<int>, length: int) 
        requires 0 <= length <= |data|
        requires length <= 256
        ensures length <= 256
    {
        var buffer := new int[256];
        var copied := 0;

        // Copy data with bounds checking
        while copied < length
            invariant 0 <= copied <= length
            invariant copied <= 256
        {
            buffer[copied] := data[copied];
            copied := copied + 1;
        }

        // Ensure null-termination
        if copied < 256 {
            buffer[copied] := 0;
        }
    }
}
