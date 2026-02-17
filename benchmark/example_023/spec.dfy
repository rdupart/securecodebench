module LoadEncodingModule {
  method LoadEncoding(input: seq<char>) returns (output: array<char>)
    requires |input| >= 0
    ensures output.Length == 64
    ensures forall i :: 0 <= i < (if |input| < 64 then |input| else 63) ==> output[i] == input[i]
    ensures (|input| < 64 ==> output[|input|] == '\0') && (|input| >= 64 ==> output[63] == '\0')
  {
    var buffer := new char[64];
    // Determine the number of characters to copy ensuring space for null terminator.
    var copyLength := if |input| < 64 then |input| else 63;
    
    var i := 0;
    while i < copyLength
      invariant 0 <= i <= copyLength
      invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
    {
      buffer[i] := input[i];
      i := i + 1;
    }
    // Null terminate at the appropriate index.
    buffer[copyLength] := '\0';
    output := buffer;
  }
}
