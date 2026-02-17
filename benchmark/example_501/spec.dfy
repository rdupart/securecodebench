module MyModule {
  class MyObject {
    var data: int
    constructor(d: int)
      ensures data == d
    { data := d; }
  }

  // Safe accessor: caller must provide a valid (non-null) object reference
  method SafeAccess(obj: MyObject) returns (result: int)
    ensures result == obj.data
  {
    result := obj.data;
  }

  // Total, defensive accessor: explicitly handles null before dereference
  method CheckedAccess(obj: MyObject?) returns (ok: bool, result: int)
    ensures ok ==> obj != null
    ensures ok ==> result == obj.data
    ensures !ok ==> obj == null
  {
    if obj == null {
      ok := false;
      result := 0;
    } else {
      ok := true;
      result := obj.data;
    }
  }
}
