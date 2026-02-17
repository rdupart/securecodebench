module Iowarrior {
    predicate ValidDataLength(data_len: int) {
        0 <= data_len <= 256
    }

    method Write(data: seq<bv8>) returns (result: int)
        requires |data| >= 0
        requires ValidDataLength(|data|)
        ensures 0 <= result <= |data|
    {
        if |data| <= 256 {
            result := |data|;
        } else {
            result := 0; // Return 0 to indicate no data was written
        }
    }
}
