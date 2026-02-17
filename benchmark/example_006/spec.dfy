module PngChunkSpec {

  class PngChunk {
    var length: int
    var chunkType: int
    var data: seq<int>

    constructor(l: int, ct: int, d: seq<int>)
      requires l >= 0
      requires |d| >= 0
      ensures length == l && chunkType == ct && data == d
    {
      length := l;
      chunkType := ct;
      data := d;
    }

    method HandleSCAL()
      requires chunkType == 0x7363616C
      requires length >= 18
      requires |data| >= 18
      // Ensure that the 8 bytes for width/height are valid for conversion
      requires forall i :: 10 <= i < 18 ==> 0 <= data[i] < 256
      ensures |data| >= 18
    {
      var widthSeq := data[10..14];
      var heightSeq := data[14..18];
      var width := ToUInt32(widthSeq);
      var height := ToUInt32(heightSeq);
      // width and height are now safely computed
    }

    function ToUInt32(s: seq<int>) : int
      requires |s| == 4
      requires forall i :: 0 <= i < 4 ==> 0 <= s[i] < 256
      ensures 0 <= ToUInt32(s) < 4294967296
    {
      s[0] * 16777216 + s[1] * 65536 + s[2] * 256 + s[3]
    }
  }
}
