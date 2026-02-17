module MPEG4Processing {
  predicate SafeLength(data_len: int, buffer_size: int) {
    0 <= data_len <= buffer_size
  }

  method ProcessMPEG4Data(data: seq<int>, length: int) returns (buffer: array<int>)
    requires SafeLength(length, 256)
    requires |data| >= length
    ensures buffer.Length == 256
    ensures forall j :: 0 <= j < length ==> buffer[j] == data[j]
  {
    buffer := new int[256];
    var i := 0;
    while i < length
      invariant 0 <= i <= length
      invariant forall j :: 0 <= j < i ==> buffer[j] == data[j]
    {
      buffer[i] := data[i];
      i := i + 1;
    }
  }
}
