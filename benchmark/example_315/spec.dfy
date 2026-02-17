module ProcessData {
  // Upper bound that prevents 32-bit overflow during allocation
  const MaxInt32: int := 2147483647

  // Length is safe for a 32-bit allocation (e.g., allocating 2*length won't overflow)
  predicate SafeLength(length: int) {
    0 <= length <= MaxInt32 / 2
  }

  method ProcessData(length: int, data: seq<bv8>) returns (buffer: array<bv8>)
    requires SafeLength(length)
    requires |data| <= length
    ensures  buffer.Length == length
    ensures  forall i :: 0 <= i < |data| ==> buffer[i] == data[i]
    ensures  |data| < length ==> buffer[|data|] == (0 as bv8)
  {
    buffer := new bv8[length];

    var i := 0;
    while i < |data|
      invariant 0 <= i <= |data|
      invariant buffer.Length == length
      invariant forall j :: 0 <= j < i ==> buffer[j] == data[j]
      decreases |data| - i
    {
      buffer[i] := data[i];
      i := i + 1;
    }

    if |data| < length {
      buffer[|data|] := (0 as bv8);
    }
  }
}
