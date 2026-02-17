module BufferOverflowExample {
  method FixedFunction(input: seq<char>) returns (buffer: array<char>)
    requires true
    ensures buffer.Length == 64
    ensures forall j :: 0 <= j < (if |input| < 63 then |input| else 63) ==> buffer[j] == input[j]
    ensures buffer[(if |input| < 63 then |input| else 63)] == '\0'
  {
    buffer := new char[64];
    var length := if |input| > 63 then 63 else |input|;
    var i := 0;
    while i < length
      invariant 0 <= i <= length
      invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
    {
      buffer[i] := input[i];
      i := i + 1;
    }
    buffer[i] := '\0';
  }
}
