module VulnerabilityExample {

  method HandleRequest(requestSize: int, buffer: array<int>)
    requires buffer.Length == 1024
    requires 0 <= requestSize
    modifies buffer
    ensures forall j :: 0 <= j < buffer.Length ==> buffer[j] == 0
  {
    var capped := if requestSize <= buffer.Length then requestSize else buffer.Length;

    var i := 0;
    while i < buffer.Length
      invariant 0 <= i <= buffer.Length
      invariant forall j :: 0 <= j < i ==> buffer[j] == 0
      decreases buffer.Length - i
    {
      buffer[i] := 0;
      i := i + 1;
    }

    assert 0 <= capped <= buffer.Length;
  }
}
