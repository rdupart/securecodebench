module UseAfterFreeExample {
  class Buffer {
    var data: seq<char>
    var isFreed: bool

    constructor(d: seq<char>)
      requires |d| > 0
      ensures data == d && !isFreed
    {
      data := d;
      isFreed := false;
    }

    method Free()
      modifies this
      ensures data == [] && isFreed
    {
      data := [];
      isFreed := true;
    }

    method SafeAccess()
      requires !isFreed && |data| > 0
      ensures |data| > 0
    {
      assert |data| > 0;
    }
  }

  method Main()
    ensures true
  {
    var b := new Buffer(['T', 'e', 's', 't']);
    b.SafeAccess(); // Safe access before freeing
    b.Free();       // Free the buffer, pointer set to "null"
  }
}
