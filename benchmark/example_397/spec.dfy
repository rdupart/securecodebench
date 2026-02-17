module IntegerOverflowExample {
  // Predicate ensuring the size doesn't overflow when multiplied by 4
  predicate ValidSize(size: int)
    // 536870911 is 2147483647 / 4
  {
    0 <= size && size <= 536870911
  }

  method ProcessData(size: int) returns (buffer: array<int>)
    requires ValidSize(size)
    ensures buffer.Length == size * 4
  {
    buffer := new int[size * 4];
    // Further processing...
  }
}
