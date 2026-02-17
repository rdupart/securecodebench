module BufferOverflowExample {
  predicate SafeCopy(copied: int, buf_size: int) {
    0 <= copied <= buf_size
  }

  method Authenticate(input: seq<char>) returns (copied: int)
    requires |input| >= 0
    ensures SafeCopy(copied, 256)
    ensures copied == if |input| < 256 then |input| else 256
  {
    // Allocate a fixed-size buffer of 256 characters
    var buffer := new char[256];
    // Determine how many characters to copy (simulate strncpy)
    var n := if |input| < 256 then |input| else 256;
    var i := 0;
    while i < n
      invariant 0 <= i <= n
      invariant n == if |input| < 256 then |input| else 256
      invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
    {
      buffer[i] := input[i];
      i := i + 1;
    }
    // If there's space, null-terminate the buffer
    if n < 256 {
      buffer[n] := '\0';
    }
    copied := n;
  }
}
