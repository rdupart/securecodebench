module MPEG4FrameUseAfterFree {
  class MPEG4Frame {
    var data: string
    constructor(d: string) 
      ensures data == d
    {
      data := d;
    }
  }

  method ProcessFrame(frame: MPEG4Frame)
  {
    // Process the frame before it's deallocated
    print "Processing frame data: " + frame.data;
  }

  method HandleMPEG4Data(input: string)
    requires input != ""
  {
    var frame := new MPEG4Frame(input);
    ProcessFrame(frame);
    // In a system with manual memory management, the frame would be freed after processing,
    // guaranteeing no use-after-free vulnerability.
  }
}
