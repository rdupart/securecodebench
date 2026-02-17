module SafeConcat {
  method SafeConcat(s1: seq<int>, s2: seq<int>) returns (res: seq<int>)
    ensures |res| == |s1| + |s2|
    ensures forall i :: 0 <= i < |s1| ==> res[i] == s1[i]
    ensures forall j :: 0 <= j < |s2| ==> res[|s1| + j] == s2[j]
  {
    // Sequence concatenation in Dafny is total and bounds-safe,
    // so simply using the built-in '+' operator is enough to
    // guarantee the post-conditions and prevent out-of-bounds access.
    res := s1 + s2;
  }
}
