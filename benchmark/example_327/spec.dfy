module BufferModule {
  class Buffer {
    var data: array?<int>
    var size: int

    constructor(s: int, d: array?<int>)
      requires s >= 0
      requires d == null || d.Length >= s
    {
      size := s;
      data := d;
    }

    method ProcessBuffer()
      requires size >= 0
      requires data == null || data.Length >= size
      ensures data == null || size == 0 || data.Length > 0
    {
      if size > 0 && data != null {
        var firstElement := data[0];
        // Additional safe processing can occur here
      } else {
        // No unsafe memory access
      }
    }
  }
}
