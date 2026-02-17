module FormatStringVulnerability {
  // The format string is considered safe if it is the fixed literal "%s" or it contains no '%' characters.
  predicate SafeFormatString(s: seq<char>) {
    s == "%s" || (forall i :: 0 <= i < |s| ==> s[i] != '%')
  }

  method UpdateProgressInfo(job: int, info: int)
    requires info >= 0
    ensures true
  {
    // Implementation would go here
  }
  
  method ExoJobInfoMessage(job: int, message: seq<char>)
    requires |message| > 0
    ensures true
  {
    // To avoid any format string vulnerabilities, the fix uses a safe, fixed format string.
    var fixedFormat := "%s";
    assert SafeFormatString(fixedFormat);
    // Here the actual call would use, for example, printf(fixedFormat, message)
  }

  // Lemma showing that the literal "%s" is safe.
  lemma SafeFormatStringLiteral()
    ensures SafeFormatString("%s")
  {
    // The literal "%s" satisfies the predicate by definition.
  }
}
