module UseAfterFree {
  class Buffer {
    var data: seq<char>

    constructor(d: seq<char>)
      ensures data == d
    {
      data := d;
    }

    method Free() modifies this
      ensures data == []
    {
      data := [];
    }

    method IsFreed() returns (freed: bool)
      ensures freed == (data == [])
    {
      freed := (data == []);
    }
  }

  method Test() {
    var buf := new Buffer(['H', 'e', 'l', 'l', 'o', ',', ' ', 'W', 'o', 'r', 'l', 'd', '!']);
    buf.Free();
    var isFreed := buf.IsFreed();
    assert isFreed; // ensures safe memory access after free
  }
}
