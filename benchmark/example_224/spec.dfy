module AudioDataModule {
    method ReadAudioData(length: int) returns (safe_length: int)
        requires length >= 0
        ensures 0 <= safe_length <= 256
        ensures safe_length <= length
    {
        if length > 256 {
            safe_length := 256;
        } else {
            safe_length := length;
        }
    }
}
