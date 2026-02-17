module UseAfterFreeExample {

  class Buffer {
    var data: seq<char>

    constructor(d: seq<char>)
      requires |d| >= 0
      ensures data == d
    {
      data := d;
    }

    method Free() 
      modifies this
      ensures data == []
    {
      data := [];
    }

    method Access() returns (result: seq<char>)
      ensures result == data
    {
      return data;
    }
  }

  method Main() {
    var buf := new Buffer(['S', 'e', 'n', 's', 'i', 't', 'i', 'v', 'e', ' ', 'D', 'a', 't', 'a']);
    buf.Free();
    var output := buf.Access(); // Should return [] after Free
    assert output == [];
  }
}
