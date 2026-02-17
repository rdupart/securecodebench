module DccpOptions {
    method ParseOptions(length: int)
        requires 0 <= length <= 255
        ensures length == 0 || (0 < length <= 255)
    {
        // If length is invalid, we do not proceed with further processing
        if length == 0 || length > 255 {
            return;
        }
        // Safe processing occurs here
    }
}
