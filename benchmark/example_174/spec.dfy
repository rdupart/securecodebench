module FormatStringVulnerability {

  // The format must be non-empty and the caller must supply a non-negative
  // number of argument strings.
  predicate SafeFormatLength(format_len: int, args_len: int)
  {
    format_len > 0 && args_len >= 0
  }

  // A “safe” format string contains no '%' characters, so it cannot introduce
  // uncontrolled format specifiers.
  predicate SafeFormatString(format: seq<char>)
  {
    forall i | 0 <= i < |format| :: format[i] != '%'
  }

  // Concatenate a sequence of argument strings, inserting a separator
  // between each element.
  function Flatten(args: seq<seq<char>>, sep: seq<char>): seq<char>
    decreases |args|
  {
    if |args| == 0 then
      []
    else if |args| == 1 then
      args[0]
    else
      args[0] + sep + Flatten(args[1..], sep)
  }

  // Build the final, safe string that would be passed to an underlying
  // print routine:   format + arg0 + ',' + arg1 + ',' + …
  method SafeFormat(format: seq<char>, args: seq<seq<char>>) returns (result: seq<char>)
    requires SafeFormatLength(|format|, |args|)
    requires SafeFormatString(format)
    ensures  result == format + Flatten(args, [','])
  {
    result := format + Flatten(args, [',']);
  }
}
