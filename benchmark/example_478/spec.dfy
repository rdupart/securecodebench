module DocumentProcessing {
  function CopyLen(n: int): int
    requires n >= 0
    ensures 0 <= CopyLen(n) <= 255
    ensures CopyLen(n) <= n
  {
    if n > 255 then 255 else n
  }

  method ProcessDocument(input: seq<char>) returns (output: array<char>)
    requires |input| >= 0
    ensures output.Length == 256
    ensures forall i :: 0 <= i < CopyLen(|input|) ==> output[i] == input[i]
    ensures output[CopyLen(|input|)] == '\0'
    ensures forall i :: CopyLen(|input|) < i < 256 ==> output[i] == '\0'
  {
    var amountToCopy := CopyLen(|input|);
    var buffer := new char[256];

    var i := 0;
    while i < amountToCopy
      invariant 0 <= i <= amountToCopy
      invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
    {
      buffer[i] := input[i];
      i := i + 1;
    }

    buffer[amountToCopy] := '\0';

    i := amountToCopy + 1;
    while i < 256
      invariant amountToCopy + 1 <= i <= 256
      invariant buffer[amountToCopy] == '\0'
      invariant forall j :: 0 <= j < amountToCopy ==> buffer[j] == input[j]
      invariant forall j :: amountToCopy < j < i ==> buffer[j] == '\0'
    {
      buffer[i] := '\0';
      i := i + 1;
    }

    output := buffer;
  }
}
