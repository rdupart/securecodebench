module MPEG4Processor {
  predicate SafeCopy(src_len: int, buf_size: int) {
    0 <= src_len <= buf_size
  }

  method ProcessMPEG4Data(data: array<int>, length: int)
    requires 0 <= length <= data.Length
    requires SafeCopy(length, 256)
  {
    // Create a fixed-size buffer.
    var buffer := new int[256];

    // Determine how many elements to copy.
    var copied := if length < 256 then length else 256;

    // Only run the loop if there is at least one element to copy.
    if copied > 0 {
      for i := 0 to copied - 1
        invariant 0 <= i <= copied
        invariant forall j :: 0 <= j < i ==> buffer[j] == data[j]
      {
        buffer[i] := data[i];
      }
    }

    // Null-terminate the buffer if there is room.
    if copied < 256 {
      buffer[copied] := 0;
    }
  }
}
