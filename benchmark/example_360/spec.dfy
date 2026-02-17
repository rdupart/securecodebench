module ZIPEncodeSpec {
  predicate ValidInput(input: array<int>, input_size: int) {
    0 <= input_size <= input.Length && input_size <= 256
  }

  method ZIPEncode(input: array<int>, input_size: int)
    requires ValidInput(input, input_size)
    modifies input
    ensures forall i :: 0 <= i < input_size ==> input[i] == 0
  {
    var buffer := new int[256];
    var i := 0;
    while i < input_size
      invariant 0 <= i <= input_size
      invariant input_size <= input.Length
      invariant forall j :: 0 <= j < i ==> input[j] == 0
    {
      buffer[i] := input[i];
      input[i] := 0;
      i := i + 1;
    }
  }
}
