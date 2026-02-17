module PackLinuxElf64 {

  class PackLinuxElf64 {
    var data: array?<int>
    var size: int

    predicate Valid()
      reads this
    {
      size >= 0 &&
      (data == null || data.Length == size)
    }

    constructor(initSize: int)
      requires initSize >= 0
      ensures size == initSize
      ensures data == null
      ensures Valid()
    {
      size := initSize;
      data := null;
    }

    method unpack()
      requires Valid()
      requires size > 0
      modifies this
      ensures data != null
      ensures data.Length == size
      ensures Valid()
    {
      if data == null {
        data := new int[size];
      }
    }

    method free()
      requires Valid()
      modifies this
      ensures data == null
      ensures Valid()
    {
      data := null;
    }
  }
}
