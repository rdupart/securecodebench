module FormatStringFix {

  method SafeFormat(input: seq<char>) returns (formattedOutput: seq<char>)
    requires |input| > 0
    ensures |formattedOutput| == |input| + 4 // Adding four characters for two "%s" specifiers
  {
    formattedOutput := SafeFormatString(input);
  }

  method BadFormat(input: seq<char>) returns (unsafeOutput: seq<char>)
    requires |input| > 0
    ensures unsafeOutput == input // Directly using input without format specifier
  {
    unsafeOutput := input;
  }

  function SafeFormatString(input: seq<char>): seq<char>
    ensures |SafeFormatString(input)| == |input| + 4
  {
    "%" + "s" + input + "%s"
  }
}
