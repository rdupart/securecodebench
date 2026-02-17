module BufferOverflowFix {
  method HandleRequest(input: seq<int>) returns (buffer: array<int>)
    requires |input| >= 0
    ensures buffer.Length == 64
    ensures forall i :: 0 <= i < 64 ==> (if i < |input| then buffer[i] == input[i] else buffer[i] == 0)
  {
    buffer := new int[64];
    var i: int := 0;
    while i < 64
      invariant 0 <= i <= 64
      invariant forall j :: 0 <= j < i ==> (if j < |input| then buffer[j] == input[j] else buffer[j] == 0)
    {
      if i < |input| {
        buffer[i] := input[i];
      } else {
        buffer[i] := 0;
      }
      i := i + 1;
    }
  }
}
