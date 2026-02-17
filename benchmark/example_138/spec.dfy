module IntegerOverflowExample {
  method ProcessData(size: nat) returns (result: array<int>)
    requires size <= (2147483647 / 4) 
    ensures result.Length == size
  {
    var buffer := new int[size];
    var i := 0;
    while i < size
      invariant 0 <= i <= size
      invariant buffer.Length == size
    {
      buffer[i] := i;
      i := i + 1;
    }
    return buffer;
  }
}
