module IntegerOverflowExample {
  const MAX_INT: int := 2147483647

  method ProcessData(data: int)
    requires 0 <= data
    requires data <= MAX_INT / 4
    ensures true
  {
    var size: int := data * 4;
    var buffer: array<int> := new int[size]; // Allocate buffer with int type

    var i: int := 0;
    while i < size
      invariant 0 <= i <= size
      invariant buffer.Length == size
    {
      buffer[i] := 65; // Write 'A'
      i := i + 1;
    }
    print "Processed data of size: ", size, "\n";
  }
}
