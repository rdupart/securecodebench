module CInArchive {
  class CInArchive {
    var PackPositions: seq<int>
    var PackPositionsSize: int

    constructor(p: seq<int>, s: int)
      requires s >= 0
      requires |p| == s
    {
      PackPositions := p;
      PackPositionsSize := s;
    }

    method ReadAndDecodePackedStreams()
      requires PackPositionsSize >= 0
      requires PackPositionsSize == 0 || |PackPositions| > 0
      ensures PackPositionsSize == 0 || |PackPositions| > 0
    {
      if PackPositionsSize == 0 {
        return;
      }
      var pos := PackPositions[0];
      print pos;
    }
  }
}
