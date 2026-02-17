module UseAfterFreeExample {
  class Buffer {
    var data: seq<char>

    constructor(d: seq<char>)
      ensures data == d
    {
      data := d;
    }

    method Process()
      modifies this
      ensures data == []
    {
      if |data| > 0 {
        // "Free" the buffer and nullify it by setting to empty sequence.
        data := [];
      }
    }
  }

  method Main() {
    var buf := new Buffer(['H', 'e', 'l', 'l', 'o', ',', ' ', 'W', 'o', 'r', 'l', 'd', '!']);
    buf.Process();
    assert buf.data == [];
  }
}
