module SLPDKnownDA {

  class DataHolder {
    var contents: seq<char>

    constructor(c: seq<char>)
      ensures contents == c
    {
      this.contents := c;
    }
  }

  class SLPDKnownDA {
    var data: DataHolder?  // null means “freed / no data”

    constructor()
      ensures data == null
    {
      this.data := null;
    }

    // Models "free then null": after FreeData, the pointer is definitely null.
    method FreeData()
      modifies this
      ensures data == null
    {
      this.data := null;
    }

    // Replaces any existing data with fresh data.
    // Security property: after replacement, there is exactly one live reference
    // from this.data, and "freeing" always nulls it out.
    method Add(new_data: seq<char>)
      modifies this
      ensures data != null
      ensures data.contents == new_data
    {
      if this.data != null {
        this.data := null;
      }
      this.data := new DataHolder(new_data);
    }

    method IsDataSome() returns (r: bool)
      ensures r == (data != null)
    {
      r := this.data != null;
    }
  }
}
