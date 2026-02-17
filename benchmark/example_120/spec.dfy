module UseAfterFreeExample {
  class Buffer {
    var data: int

    constructor()
    {
      data := -1; // -1 indicates unallocated state.
    }

    method Allocate()
      modifies this
      ensures data != -1
    {
      data := 0; // Simulate allocation.
    }

    method Free()
      modifies this
      ensures data == -1
    {
      data := -1; // Simulate free.
    }

    method Use() returns (result: int)
      ensures (data == -1 ==> result == -1) && (data != -1 ==> result == data)
    {
      return data; // Return data (will be -1 if freed).
    }
  }

  method Main() {
    var buf := new Buffer();
    buf.Allocate();
    buf.Free();
    var value := buf.Use(); // Accessing the buffer after free returns -1.
    assert value == -1;
  }
}
