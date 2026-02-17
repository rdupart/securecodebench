module Jpeg2000Processing {
  method ProcessJpeg2000Data(data: seq<int>, size: int)
    requires 0 <= size <= 100
    requires |data| >= size
    ensures true // Security property: no buffer overflow occurs.
  {
    var buffer := new int[101];
    if size > 0 {
      // Copy data to buffer safely
      for i := 0 to size - 1
        invariant 0 <= i <= size
        invariant forall j :: 0 <= j < i ==> buffer[j] == data[j]
      {
        buffer[i] := data[i];
      }
    }
    if size < 101 {
      buffer[size] := 0; // Null-terminate buffer if space is available.
    }
  }
}
