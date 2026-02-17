module IntegerOverflowFix {
  const MaxInt: int := 2147483647

  method ProcessData(input: int) 
    requires input >= 0 && input <= MaxInt - 100
    ensures true
  {
    var totalSize: int := 100 + input;
    var buffer: array<char> := new char[totalSize];

    var i: int := 0;
    while i < totalSize
      invariant 0 <= i <= totalSize
      invariant buffer.Length == totalSize
    {
      buffer[i] := 'A';
      i := i + 1;
    }
  }
}
