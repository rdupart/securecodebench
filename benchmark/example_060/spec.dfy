module ArrayBufferSpec {
    method ProcessArrayBuffer(length: int) returns (buffer: array<int>)
        requires length >= 0
        ensures length == 0 ==> buffer.Length == 0
        ensures length > 0 ==> buffer.Length == length
    {
        if length == 0 {
            buffer := new int[0];
        } else {
            buffer := new int[length];
            buffer[0] := 1; // Safe access
        }
    }
}
