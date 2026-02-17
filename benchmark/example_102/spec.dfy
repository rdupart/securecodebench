module UseAfterFreeExample {

  // A simple data class to simulate allocated memory.
  class Data {
    var value: int
    constructor(v: int)
      ensures value == v
    {
      value := v;
    }
  }

  // The Buffer class contains a pointer to Data (which can be null).
  class Buffer {
    var data: Data?

    constructor(d: int)
      ensures data != null && data.value == d
    {
      data := new Data(d);
    }

    method Process()
      modifies this
      ensures data == null
    {
      if data != null {
        // Simulate processing and freeing the data.
        data := null; // Nullify pointer after freeing.
      }
    }
  }

  method Main()
    ensures true
  {
    var buf := new Buffer(1); // Simulate allocated data.
    buf.Process();
    // Ensure that data is not accessed after being freed.
    assert buf.data == null;
  }
}
