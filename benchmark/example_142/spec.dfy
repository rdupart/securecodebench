module IntegerOverflowExample {
  method process_data(size: int)
    requires 0 <= size <= 536870911  // Avoids 32-bit overflow when multiplying by 4
    ensures true
  {
    var buffer_size := size * 4;
    var buffer := new int[buffer_size];

    var i := 0;
    while i < size
      invariant 0 <= i <= size
      invariant buffer.Length == buffer_size
    {
      buffer[i] := i;
      i := i + 1;
    }
  }
}
