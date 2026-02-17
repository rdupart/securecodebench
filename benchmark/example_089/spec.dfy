module UseAfterFreeSafe {

  method ProcessNodes(count: int)
    requires count >= 0
    ensures true
  {
    var remaining := count;
    while remaining > 0
      invariant remaining >= 0
      decreases remaining
    {
      remaining := remaining - 1;
    }
  }
}
