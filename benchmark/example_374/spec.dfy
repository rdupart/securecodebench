module MpegtsSection {
  class Section {
    var data: array<int>
    var size: int

    constructor(d: array<int>, s: int)
      requires 0 <= s
      requires d.Length == s
      ensures data == d
      ensures size == s
    {
      data := d;
      size := s;
    }
  }

  method gst_mpegts_section_new(buffer: array<int>) returns (section: Section?)
    requires buffer.Length >= 2
    ensures section == null || section.size + 2 <= buffer.Length
  {
    // buffer.Length >= 2 by precondition, so reading buffer[1] is safe
    var s := buffer[1];

    // Reject malformed/truncated buffers before any allocation based on s
    if s < 0 || s + 2 > buffer.Length {
      section := null;
      return;
    }

    var a := new int[s];
    section := new Section(a, s);
  }
}
