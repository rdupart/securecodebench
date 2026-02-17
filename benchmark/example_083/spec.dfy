module Mpeg4Processor {
  predicate ValidBufferSize(bufferSize: int) {
    0 <= bufferSize <= 1024
  }

  method ProcessMpeg4Data(data: seq<int>)
    requires |data| >= 8
    requires ValidBufferSize(data[0] + data[1])
    ensures ValidBufferSize(data[0] + data[1])
  {
    var bufferSize := data[0] + data[1];
    assert ValidBufferSize(bufferSize);

    var buffer := new int[bufferSize];

    if bufferSize > 0 {
      // Initialize buffer to avoid uninitialized memory usage
      for i := 0 to bufferSize - 1
        invariant 0 <= i <= bufferSize
      {
        buffer[i] := 0;
      }
    }

    // Safely copy data into buffer, ensuring no overflow occurs
    var lengthToCopy := |data| - 2;
    if lengthToCopy > bufferSize {
      lengthToCopy := bufferSize;
    }
    if lengthToCopy > 0 {
      for i := 0 to lengthToCopy - 1
        invariant 0 <= i <= lengthToCopy
      {
        buffer[i] := data[i + 2];
      }
    }
  }
}
