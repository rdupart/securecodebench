module BufferOverflowExample {

  method SafeFunction(input: seq<int>) returns (buffer: array<int>)
    ensures buffer.Length == 10
    ensures forall i :: 0 <= i < 10 && i < |input| ==> buffer[i] == input[i]
    ensures forall i :: |input| <= i < 10 ==> buffer[i] == 0
  {
    buffer := new int[10];
    var i := 0;

    while i < 10
      invariant 0 <= i <= 10
      invariant buffer.Length == 10
      invariant forall j :: 0 <= j < i && j < |input| ==> buffer[j] == input[j]
      invariant forall j :: 0 <= j < i && j >= |input| ==> buffer[j] == 0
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
