module SudoBufferOverflow {
  // A helper function that computes the number of characters copied from input.
  function CLen(input: seq<char>) : int {
    if |input| < 100 then |input| else 99
  }

  method FixedFunction(input: seq<char>) returns (buffer: array<char>)
    requires |input| <= 100
    ensures buffer.Length == 100
    ensures forall i :: 0 <= i < CLen(input) ==> buffer[i] == input[i]
    ensures buffer[CLen(input)] == '\0'
    ensures forall i :: CLen(input) < i < 100 ==> buffer[i] == '\0'
  {
    buffer := new char[100];
    var cLen := CLen(input);
    var i := 0;
    while i < cLen
      invariant 0 <= i <= cLen
      invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
    {
      buffer[i] := input[i];
      i := i + 1;
    }
    buffer[cLen] := '\0'; // Null-terminate the copied part.
    i := cLen + 1;
    while i < 100
      invariant cLen < i <= 100
      invariant forall j :: 0 <= j < cLen ==> buffer[j] == input[j]
      invariant forall j :: cLen <= j < i ==> buffer[j] == '\0'
    {
      buffer[i] := '\0';
      i := i + 1;
    }
  }
}
