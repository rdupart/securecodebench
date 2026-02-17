module VulnerabilityExample {
  predicate SafeCopy(src_len: int, buf_size: int) {
    0 <= src_len <= buf_size
  }

  method SafeFunction(userInput: seq<bv8>) returns (copied: int)
    requires |userInput| <= 256
    ensures SafeCopy(copied, 256)
    ensures copied == |userInput|
  {
    copied := |userInput|;
  }
}
