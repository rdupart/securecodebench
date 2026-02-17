module CmdKeywordsSpec {
  predicate IsSafeKeyword(keywords: seq<char>) {
    forall i :: 0 <= i < |keywords| ==> keywords[i] != '%'
  }

  method CmdKeywords(keywords: seq<char>) returns (safeKeywords: seq<char>)
    requires |keywords| >= 0
    ensures IsSafeKeyword(safeKeywords)
  {
    var s: seq<char> := [];
    var i: int := 0;
    while i < |keywords|
      invariant 0 <= i <= |keywords|
      invariant IsSafeKeyword(s)
    {
      if keywords[i] != '%' {
        s := s + [keywords[i]];
      }
      i := i + 1;
    }
    safeKeywords := s;
  }
}
