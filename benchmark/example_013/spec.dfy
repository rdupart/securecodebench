module BufferOverflowExample {
  method SafeFunction(input: seq<char>) returns (buffer: array<char>)
    requires true
    ensures buffer.Length == 64
    ensures forall i :: 0 <= i < (if |input| < 63 then |input| else 63) ==> buffer[i] == input[i]
    ensures (|input| < 63 ==> buffer[|input|] == '\0') && (|input| >= 63 ==> buffer[63] == '\0')
  {
    buffer := new char[64];
    var copyLen: int := if |input| < 63 then |input| else 63;
    var i: int := 0;
    while i < copyLen
      invariant 0 <= i <= copyLen
      invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
    {
      buffer[i] := input[i];
      i := i + 1;
    }
    buffer[copyLen] := '\0';
  }
}
