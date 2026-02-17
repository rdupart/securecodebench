module PhpEscapeHtmlEntities {
  // Upper bound that guarantees 6 * |input| fits into a signed 32-bit int
  const MAX_SAFE_LEN: int := 357913941

  // EscapeHtmlEntities never lets the multiplication overflow
  method EscapeHtmlEntities(input: seq<char>) returns (output: seq<char>)
    requires 0 <= |input| <= MAX_SAFE_LEN
    ensures |output| == 6 * |input|
  {
    // Build a sequence of the required length; actual escaping is abstracted
    output := seq(6 * |input|, _ => ' ');
  }
}
