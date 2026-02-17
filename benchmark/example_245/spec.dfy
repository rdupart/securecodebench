module RTFProcessor {
    method ProcessRTF(rtf_data: seq<char>, length: int) 
        requires 0 <= length <= 256
        requires |rtf_data| == length
        ensures true
    {
        var buffer := new char[256];
        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant 0 <= i <= buffer.Length
        {
            buffer[i] := rtf_data[i];
            i := i + 1;
        }
        if i < buffer.Length {
            buffer[i] := '\0'; // Null-terminate the string
        }
    }
}
