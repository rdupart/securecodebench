module MPEG4DataSpec {
  class MPEG4Data {
    var data: seq<char>

    constructor(d: seq<char>)
      ensures data == d
    {
      data := d;
    }

    method Process() 
      modifies this
      ensures data == []
    {
      if |data| > 0 {
        print "Processing data: " + data;
        data := [];
      }
    }
  }

  method Main()
    ensures true
  {
    var mData := new MPEG4Data("Sample MPEG-4 data");
    mData.Process();
    // Ensure data is not accessible after processing
    assert mData.data == [];
  }
}
