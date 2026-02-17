module UseAfterFree {
  class ArrayObject {
    var data: array<int>
    var size: int

    constructor() {
      data := new int[0];
      size := 0;
    }

    method unserialize(serialized: string)
      modifies this
      ensures serialized == "valid" ==> (size == 10 && data.Length == 10)
      ensures serialized != "valid" ==> (size == 0 && data.Length == 0)
    {
      if serialized == "valid" {
        data := new int[10];
        size := 10;
      } else {
        data := new int[0];
        size := 0;
      }
    }

    method use_array()
      requires size == data.Length
      ensures size == data.Length // Ensure size is consistent with data length
    {
      if size > 0 {
        var i := 0;
        while i < size
          invariant 0 <= i <= size
        {
          print data[i];
          i := i + 1;
        }
      } else {
        print "Array is empty or not initialized.";
      }
    }
  }
}
