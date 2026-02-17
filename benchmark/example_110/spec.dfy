module UseAfterFreeExample {

  // Define a datatype to simulate a pointer that can be "null" (Nothing)
  datatype MaybeInt = Just(value: int) | Nothing

  class Buffer {
    var data: MaybeInt

    constructor(d: int)
      ensures data == Just(d)
    {
      data := Just(d);
    }

    method Process()
      modifies this
      ensures data == Nothing
    {
      if data != Nothing {
        // Simulate processing and free the memory by setting the pointer to Nothing
        data := Nothing;
      }
    }
  }

  method Example()
  {
    var buf := new Buffer(42);
    buf.Process();
    assert buf.data == Nothing;
  }
}
