module BufferOverflowExample {
  // Copies at most 64 chars from input into a fixed-size buffer.
  // If input is shorter than 64, the remainder is filled with '\0'.
  method SafeFunction(input: seq<char>) returns (buffer: array<char>)
    requires |input| >= 0
    ensures buffer.Length == 64
    ensures forall i :: 0 <= i < (if |input| < 64 then |input| else 64) ==> buffer[i] == input[i]
    ensures forall i :: (if |input| < 64 then |input| else 64) <= i < 64 ==> buffer[i] == '\0'
  {
    buffer := new char[64];
    var copyLength := if |input| < 64 then |input| else 64;
    var i := 0;
    while i < copyLength
      invariant 0 <= i <= copyLength
      invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
    {
      buffer[i] := input[i];
      i := i + 1;
    }
    while i < 64
      invariant copyLength <= i <= 64
      invariant forall j :: 0 <= j < copyLength ==> buffer[j] == input[j]
      invariant forall j :: copyLength <= j < i ==> buffer[j] == '\0'
    {
      buffer[i] := '\0';
      i := i + 1;
    }
  }

  method Main() {
    // A sequence of 100 'A's.
    var input: seq<char> := 
      ['A','A','A','A','A','A','A','A','A','A',
       'A','A','A','A','A','A','A','A','A','A',
       'A','A','A','A','A','A','A','A','A','A',
       'A','A','A','A','A','A','A','A','A','A',
       'A','A','A','A','A','A','A','A','A','A',
       'A','A','A','A','A','A','A','A','A','A',
       'A','A','A','A','A','A','A','A','A','A',
       'A','A','A','A','A','A','A','A','A','A',
       'A','A','A','A','A','A','A','A','A','A',
       'A','A','A','A','A','A','A','A','A','A'];
    var buffer := SafeFunction(input);
  }
}
