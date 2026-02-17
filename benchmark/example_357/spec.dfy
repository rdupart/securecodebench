module CVE_2016_6262 {
  // Returns true if the sequence contains a zero byte
  function ContainsZero(s: seq<char>): bool
  {
    exists i :: 0 <= i < |s| && s[i] == '\0'
  }

  method ProcessInput(input: seq<char>) returns (success: bool)
    requires 0 < |input| <= 10
    ensures success <==> (forall i :: 0 <= i < |input| ==> input[i] != '\0')
  {
    success := !ContainsZero(input);
  }
}
