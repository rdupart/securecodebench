module NullPointerDereference {
  class MyStruct {
    var data: int

    constructor(d: int)
      ensures data == d
    {
      data := d;
    }

    method ProcessData() 
      requires data >= 0
      ensures data >= 0 
    {
      print "Processing data: ", data, "\n";
    }
  }

  method Main() {
    var s: MyStruct? := null;
    if s == null {
      print "Error: NULL pointer dereference attempt.\n";
      return;
    }
    if s.data < 0 {
      print "Error: negative data value.\n";
      return;
    }
    s.ProcessData();
  }
}
