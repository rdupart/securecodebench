module BufferOverflowExample {
  method SafeFunction(input: seq<char>) returns (buffer: array<char>)
    requires |input| >= 0
    ensures buffer.Length == 64
    ensures forall i :: 0 <= i < (if |input| < 63 then |input| else 63) ==> buffer[i] == input[i]
    ensures buffer[if |input| < 63 then |input| else 63] == '\0'
  {
    buffer := new char[64];
    var len := if |input| < 63 then |input| else 63;
    var i := 0;
    while i < len
      invariant 0 <= i <= len
      invariant i <= 63
      invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
      decreases len - i
    {
      buffer[i] := input[i];
      i := i + 1;
    }
    buffer[len] := '\0'; // Ensure null termination
  }
}
