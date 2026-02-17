module UseAfterFreeExample {
  class Buffer {
    var data: string

    constructor(d: string)
      requires |d| > 0
      ensures data == d
    {
      data := d;
    }
  }

  method Process(b: Buffer)
    requires |b.data| > 0
  {
    print b.data;
  }

  method FixedFunction()
  {
    var buf := new Buffer("Initial data");
    Process(buf);
    // Memory is managed safely; no manual free needed
  }
}
