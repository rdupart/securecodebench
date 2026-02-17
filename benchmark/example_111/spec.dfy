module UseAfterFreeExample {
  class Buffer {
    var data: seq<char>

    constructor(d: seq<char>) 
      ensures data == d
    {
      data := d;
    }
  }

  method Process(buf: Buffer) 
    requires |buf.data| > 0 
  {
    print "Processing: ";
    print buf.data;
  }

  method FixedFunction() {
    var buf := new Buffer(['I', 'n', 'i', 't', 'i', 'a', 'l', ' ', 'd', 'a', 't', 'a']);
    if |buf.data| > 0 {
      Process(buf);
    }
    buf.data := [];
  }
}
