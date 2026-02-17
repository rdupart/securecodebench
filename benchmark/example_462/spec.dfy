module SafeEmailFilterSpec {
  predicate SafeCopy(src_len: int, buf_size: int) {
    0 <= src_len <= buf_size
  }

  method SafeEmailFilter(input: seq<char>) returns (output: seq<char>)
    ensures |output| <= 64
    ensures |output| <= |input|
    ensures output == input[..|output|]
  {
    // Determine how many characters to copy: at most 64, but not more than input length.
    var length := if |input| > 64 then 64 else |input|;
    output := input[..length];
  }
}
