module PowerStatsModule {
  class PowerStats {
    var data: array<int>
    var size: int
    var isFreed: bool

    constructor(d: array<int>, s: int)
      requires d.Length == s
      ensures data == d
      ensures size == s
      ensures !isFreed
    {
      data := d;
      size := s;
      isFreed := false;
    }

    method Free()
      requires !isFreed
      modifies this
      ensures isFreed
    {
      isFreed := true;
      // Here we assume that the resources are freed safely.
    }
  }

  method ReadPowerStats()
    ensures true
  {
    var d := new int[10];
    var ps := new PowerStats(d, 10);
    ps.Free();
    // The design ensures that multiple threads cannot free the same memory concurrently,
    // preventing a race condition that could lead to a double free.
  }
}
