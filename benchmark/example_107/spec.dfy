module UseAfterFreeExample {

  class MPEG4Frame {
    var data: seq<char>
    var processed: bool

    constructor(d: seq<char>)
      requires |d| > 0
      ensures data == d
      ensures !processed
    {
      data := d;
      processed := false;
    }

    method ProcessFrame()
      requires !processed
      modifies this
      ensures processed
      ensures data == old(data)
    {
      processed := true;
    }
  }

  method HandleMpeg4Data(input: seq<char>)
    requires |input| > 0
  {
    var frame := new MPEG4Frame(input);
    frame.ProcessFrame();
  }
}
