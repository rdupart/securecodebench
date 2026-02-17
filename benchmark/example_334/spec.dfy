module FormatStringVulnerability {
  method FixedFunction(input: string)
    requires |input| > 0
    ensures |input| > 0
  {
    var format := "{0}"; // Explicit format string to avoid format string attack
    print format, input;
  }
  
  method Main(args: array<string>)
    requires args.Length > 1
    requires |args[1]| > 0
  {
    // Directly use args[1] because a string is a sequence of char in Dafny
    FixedFunction(args[1]);
  }
}
