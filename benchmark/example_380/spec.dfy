module HunkModule {
  class Hunk {
    var data: seq<int>

    constructor(d: seq<int>)
      ensures data == d
    {
      data := d;
    }

    method FreeData()
      modifies this
      ensures data == []
    {
      data := [];
    }
  }

  method Main()
  {
    var h := new Hunk([0, 0]);
    h.FreeData();
    h.FreeData();
    assert h.data == [];
  }
}
