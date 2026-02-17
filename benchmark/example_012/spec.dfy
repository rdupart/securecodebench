module BufferOverflowExample {

  predicate SafeCopy(inputLen: int, bufSize: int)
  {
    0 <= inputLen <= bufSize
  }

  method SafeFunction(input: seq<int>) returns (buffer: array<int>)
    requires SafeCopy(|input|, 64)
    ensures buffer.Length == 64
    ensures forall i :: 0 <= i < |input| ==> buffer[i] == input[i]
    ensures forall i :: |input| <= i < 64 ==> buffer[i] == 0
  {
    buffer := new int[64];

    var i := 0;
    while i < 64
      invariant 0 <= i <= 64
      invariant buffer.Length == 64
      invariant forall j :: 0 <= j < i ==> buffer[j] == (if j < |input| then input[j] else 0)
    {
      buffer[i] := if i < |input| then input[i] else 0;
      i := i + 1;
    }
  }
}
