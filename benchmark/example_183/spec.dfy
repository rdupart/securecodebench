module BufferOverflowExample {
  predicate SafeCopy(src_len: int, buf_size: int) {
    0 <= src_len <= buf_size
  }

  method SafeFunction(input: seq<bv8>) returns (output: seq<bv8>)
    ensures |output| <= 64
    ensures |output| <= |input|
    ensures SafeCopy(|output|, 64)
    ensures (|input| <= 64 ==> output == input)
    ensures (|input| > 64  ==> output == input[..64])
  {
    var len := if |input| <= 64 then |input| else 64;
    output := input[..len];
  }
}
