module MPEG4Processing {
    predicate SafeLength(length: int) {
        0 <= length <= 1024
    }

    method ProcessMPEG4Data(data: seq<int>, length: int) 
        requires 0 <= length <= |data|
        requires SafeLength(length)
        ensures SafeLength(length)
    {
        var buffer := new int[1025]; // 1024 for data + 1 for null-termination
        var effectiveLength := if length > 1024 then 1024 else length;

        // Copy data to buffer safely
        var i := 0;
        while i < effectiveLength
            invariant 0 <= i <= effectiveLength
            invariant i < buffer.Length
            invariant i <= |data|
        {
            buffer[i] := data[i];
            i := i + 1;
        }

        // Ensure buffer is null-terminated
        buffer[effectiveLength] := 0;
    }
}
