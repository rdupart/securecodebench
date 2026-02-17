module JetDatabaseEngine {
  const MaxInt: int := 2147483647

  predicate SafeSize(size: int) {
    0 <= size && size <= MaxInt / 4 // Prevent overflow for buffer allocation
  }

  method ProcessData(size: int) returns (buffer: array<int>)
    requires SafeSize(size)
    ensures buffer.Length == size
  {
    buffer := new int[size];

    var i: int := 0;
    while i < size
      invariant 0 <= i <= size
      invariant buffer.Length == size
    {
      buffer[i] := i;
      i := i + 1;
    }
  }
}
