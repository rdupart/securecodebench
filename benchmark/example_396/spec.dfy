module SICSLOWPAN {
    method StoreFragment(index: int, offset: int, len: int) returns (result: int)
        requires 0 <= index < 4
        requires 0 <= offset < 128
        requires 0 <= len <= 127
        ensures result == -1 || result == len
    {
        if 0 <= len <= 127 {
            result := len;
        } else {
            result := -1;
        }
    }
}
