module FontProcessing {
  predicate SafeCopy(dataSize: int, bufSize: int) {
    0 <= dataSize <= bufSize
  }

  method ProcessFontData(fontData: array<int>, dataSize: int) returns (buffer: array<int>)
    requires SafeCopy(dataSize, 256)
    requires fontData.Length >= dataSize
    ensures buffer.Length == 256
    ensures forall i :: 0 <= i < dataSize ==> buffer[i] == fontData[i]
    ensures dataSize < 256 ==> buffer[dataSize] == 0
  {
    buffer := new int[256];
    var i := 0;
    while i < dataSize
      invariant 0 <= i <= dataSize
      invariant forall j :: 0 <= j < i ==> buffer[j] == fontData[j]
    {
      buffer[i] := fontData[i];
      i := i + 1;
    }
    if dataSize < 256 {
      buffer[dataSize] := 0;
    }
  }
}
