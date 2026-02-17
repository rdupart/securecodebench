module UseAfterFreeExample {
  // Simple heap object modelling allocated memory
  class Memory {
    var content: seq<char>

    constructor(c: seq<char>)
      ensures content == c
    {
      content := c;
    }
  }

  // Buffer may or may not hold a valid pointer to Memory.
  class Buffer {
    var data: Memory?

    constructor(d: seq<char>)
      ensures data != null && data.content == d
    {
      data := new Memory(d);
    }

    // Frees the memory and nullifies the pointer to avoid use-after-free.
    method Process()
      modifies this
      ensures data == null
    {
      if data != null {
        data := null; // simulate free + set to NULL
      }
    }
  }

  method Main() {
    var s := ['H','e','l','l','o',',',' ','W','o','r','l','d','!'];
    var buf := new Buffer(s);
    buf.Process();
    assert buf.data == null; // safe: pointer has been cleared
  }
}
