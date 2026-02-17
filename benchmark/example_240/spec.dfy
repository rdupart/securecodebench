module RTFBufferOverflow {
    method ProcessRTFData(rtf_data: seq<char>) returns (processedLength: int)
        requires |rtf_data| >= 0
        ensures 0 <= processedLength <= 256
        ensures processedLength <= |rtf_data|
    {
        var buffer := new char[256];
        var length := |rtf_data|;

        // Ensure length does not exceed buffer size
        if length > 255 {
            length := 255;
        }

        // Copy data into buffer
        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant forall j :: 0 <= j < i ==> buffer[j] == rtf_data[j]
        {
            buffer[i] := rtf_data[i];
            i := i + 1;
        }
        // Null-terminate
        buffer[i] := '\0';

        // Return the length of the processed data
        processedLength := i;
    }
}
