module BufferOverflowExample {
  method SafeFunction(input: seq<char>) returns (buffer: array<char>)
    requires |input| >= 0
    ensures buffer.Length == 65
    ensures forall i :: 0 <= i < (if |input| < 64 then |input| else 64) ==> buffer[i] == input[i]
    ensures buffer[(if |input| < 64 then |input| else 64)] == '\0'
  {
    buffer := new char[65]; // Allocate buffer with extra space for null-terminator
    var copyLen := if |input| < 64 then |input| else 64;

    var i := 0;
    while i < copyLen
      invariant 0 <= i <= copyLen
      invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
      decreases copyLen - i
    {
      buffer[i] := input[i];
      i := i + 1;
    }
    buffer[copyLen] := '\0'; // Null-terminate
  }
}
