module MPEG4Frame {
  class Frame {
    var data: string

    constructor(d: string)
      requires d != ""
      ensures data == d
    {
      data := d;
    }

    method Process()
      requires data != ""
      ensures data == old(data)
    {
      // Simulate processing the frame
      print "Processing frame data: " + data + "\n";
    }

    method Free()
      modifies this
      ensures data == ""
    {
      // Simulate freeing the frame
      data := "";
    }
  }

  method HandleMPEG4Data(input: string)
    requires input != ""
  {
    var frame := new Frame(input);
    frame.Process();
    frame.Free();
    // Ensure no access to frame.data after Free
  }
}
