module FlashObjectModule {

  class FlashObject {
    var data: seq<char>

    constructor(d: seq<char>) 
      requires |d| > 0
      ensures |data| > 0
    {
      data := d;
    }

    method SetInterval(interval: int)
      requires |data| > 0
    {
      print "Setting interval: ";
      print interval;
      print " Data: ";
      print data;
    }

    method FreeFlashObject()
      modifies this
      ensures |data| == 0
    {
      data := [];
    }
  }

  method Main() {
    var obj := new FlashObject("Flash Data");
    obj.SetInterval(1000);
    obj.FreeFlashObject();
    // The following call is prevented by the requires clause:
    // obj.SetInterval(2000);
  }
}
