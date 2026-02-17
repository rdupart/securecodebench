module BufferOverflowExample {
  method SafeFunction(input: seq<bv8>) returns (buffer: array<bv8>)
    requires |input| >= 0
    ensures buffer.Length == 64
    ensures forall i :: 0 <= i < (if |input| < 63 then |input| else 63) ==> buffer[i] == input[i]
    ensures buffer[(if |input| < 63 then |input| else 63)] == 0
  {
    buffer := new bv8[64];
    var length := if |input| < 63 then |input| else 63;
    var i := 0;
    while i < length
      invariant 0 <= i <= length
      invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
    {
      buffer[i] := input[i];
      i := i + 1;
    }
    buffer[length] := 0;
  }
}
