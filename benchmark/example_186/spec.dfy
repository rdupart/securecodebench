module GrantTableModule {
  class GrantTable {
    var data: array?<int>
    var size: int

    constructor(d: array<int>, s: int)
      requires d.Length == s
      ensures data == d
      ensures size == s
    {
      data := d;
      size := s;
    }

    method Free()
      modifies this
      ensures data == null
      ensures size == 0
    {
      data := null;
      size := 0;
    }
  }

  method Main() returns (grantTable: GrantTable)
    ensures grantTable.data == null
    ensures grantTable.size == 0
  {
    var d := new int[10];
    grantTable := new GrantTable(d, 10);
    grantTable.Free();
    assert grantTable.data == null; // Ensure data is freed
    assert grantTable.size == 0;     // Ensure size is reset
  }
}
