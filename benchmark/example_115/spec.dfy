module UseAfterFreeExample {

  class Buffer {
    var data: seq<char>

    constructor(d: seq<char>)
      requires |d| > 0
      ensures data == d
    {
      data := d;
    }

    method UseData()
      requires |data| > 0
      ensures data == old(data)
    {
      print data, "\n";
    }

    method Free()
      modifies this
      ensures |data| == 0
    {
      data := [];
    }
  }

  method Main() {
    var buf := new Buffer(['S','e','n','s','i','t','i','v','e',' ','d','a','t','a']);
    buf.UseData();
    buf.Free();
    // Accessing buf.UseData() here would violate its precondition
  }
}
