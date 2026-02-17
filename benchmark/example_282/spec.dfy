module AdrenoPerfCounter {
  // Largest count that guarantees (count * sizeof(elem)) fits in 32-bit signed int
  const maxSafeCount: int := 536870911  // 2^29-1

  class PerfCounterQuery {
    var size: int
    var count: int

    constructor(s: int, c: int)
      ensures size == s && count == c
    {
      size := s;
      count := c;
    }
  }

  method AdrenoPerfcounterQueryGroup(query: PerfCounterQuery) returns (result: int)
    requires query.count >= 0
    ensures (query.count >  maxSafeCount) ==> result == -1
    ensures (query.count <= maxSafeCount) ==> result == 0
  {
    if query.count > maxSafeCount {
      result := -1;
    } else {
      result := 0;
    }
  }
}
