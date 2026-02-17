module TIFFFix {

  predicate ValidParams(len: int, rps: int)
  {
    len > 0 && rps > 0
  }

  // High-level routine whose safety we want to guarantee
  method FixedFunction(len: int, rps: int)
    requires ValidParams(len, rps)
    ensures  forall s :: 0 <= s < (len + rps - 1) / rps ==> s * rps < len
  {
    StripIndicesSafe(len, rps);
  }

  // Arithmetic lemma: every generated strip index is in-bounds
  lemma StripIndicesSafe(len: int, rps: int)
    requires len > 0 && rps > 0
    ensures  forall s :: 0 <= s < (len + rps - 1) / rps ==> s * rps < len
  {
    forall s | 0 <= s < (len + rps - 1) / rps
      ensures s * rps < len
    {
      var ceil := (len + rps - 1) / rps;          // ⌈len / rps⌉
      assert s + 1 <= ceil;                       // because s < ceil
      assert (s + 1) * rps <= ceil * rps;         // rps > 0
      assert ceil * rps <= len + rps - 1;         // property of integer division
      assert (s + 1) * rps <= len + rps - 1;
      assert s * rps <= len - 1;                  // subtract positive rps
      assert s * rps < len;                       // hence in-bounds
    }
  }
}
