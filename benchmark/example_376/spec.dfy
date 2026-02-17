module UseAfterFreeExample {

  class Map {
    var data: string
    constructor(d: string)
      ensures data == d
    {
      data := d;
    }
  }

  method SendMap(m: Map)
    // 'm' is guaranteed non-null by its type
  {
    print "Sending map data: ", m.data, "\n";
  }

  method Disconnect(m: Map?) returns (mRet: Map?)
    requires m != null          // only valid, allocated maps may be freed
    ensures  mRet == null       // caller receives a cleared (null) pointer
  {
    // Simulate free and clear the reference
    mRet := null;
  }

  method ProcessMap() {
    var m: Map? := new Map("Map Data");   // allocate
    if m != null {
      SendMap(m as Map);                  // safe use while valid
    }

    m := Disconnect(m);                   // free and null-out
    assert m == null;                     // cannot be used after free
  }
}
