module VideoBuffer {
  class Video {
    var width: int
    var height: int

    constructor(w: int, h: int)
      ensures width == w && height == h
    {
      width := w;
      height := h;
    }

    method ff_get_buffer() returns (result: int)
      requires width > 0 && height > 0
      modifies this
      ensures result == 0 || (result == -1 && width == 0 && height == 0)
    {
      if width * height * 3 > 1000000 {
        width := 0;
        height := 0;
        result := -1;
      } else {
        result := 0;
      }
    }
  }
}
