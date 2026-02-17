module FormatStringVulnerability {
  predicate SafeLength(input_len: int, max_len: int) {
    0 <= input_len <= max_len
  }

  method SafeStringRead(input: seq<char>) returns (buffer: seq<char>)
    requires |input| <= 255
    ensures |buffer| <= 255
    ensures buffer == input
  {
    buffer := input; // Safe copy since we ensured length is within bounds
  }
}
