module UseAfterFreeExample {
  class Object {
    var id: int
    var data: seq<char>

    constructor(id: int, data: seq<char>)
      ensures this.id == id
      ensures this.data == data
    {
      this.id := id;
      this.data := data;
    }

    method Free()
      modifies this
      ensures |this.data| == 0
    {
      // Simulate freeing the data
      this.data := [];
    }

    method Nullify()
      modifies this
      ensures |this.data| == 0
    {
      // Simulate nullifying the pointer after free
      this.data := [];
    }
  }

  method TestUseAfterFree(o: Object)
    modifies o
    ensures |o.data| == 0
  {
    o.Free();
    o.Nullify();
    assert |o.data| == 0;
  }
}
