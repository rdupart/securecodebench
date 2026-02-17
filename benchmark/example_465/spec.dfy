module VulnerabilitySpec {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method HandleRequest(input: seq<char>) returns (copied: int)
        requires |input| >= 0
        ensures SafeCopy(copied, 64)
        ensures copied <= |input|
    {
        var buffer := new char[64];
        if |input| <= 64 {
            copied := |input|;
        } else {
            copied := 64;
        }
    }
}
