module CVE_2018_5207 {
    predicate SafeLength(format_len: int, arg_len: int, buf_size: int) {
        0 <= format_len <= buf_size && 0 <= arg_len <= buf_size
    }

    method SafeFunction(format: seq<char>, args: seq<seq<char>>) returns (result: seq<char>)
        requires |format| > 0
        requires |args| > 0
        requires SafeLength(|format|, |args[0]|, 100)
        ensures |result| <= 100
    {
        var totalLength := |format| + |args[0]|;
        if totalLength <= 100 {
            result := format + args[0];
        } else {
            var availableLength := 100 - |format|;
            result := format + args[0][..availableLength];
        }
    }
}
