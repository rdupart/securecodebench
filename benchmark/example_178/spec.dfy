module JPEGLSCodec {
  class Image {
    var width: int
    var height: int
    var data: array<int>

    constructor(w: int, h: int)
      requires w >= 0 && h >= 0
      ensures width == w && height == h
      ensures data.Length == w * h
    {
      width := w;
      height := h;
      data := new int[w * h];
    }
  }

  predicate ValidDimensions(img: Image, x: int, y: int, w: int, h: int)
    reads img
  {
    0 <= x && 0 <= y &&
    0 <= w && 0 <= h &&
    x + w <= img.width &&
    y + h <= img.height
  }

  method DecodeExtent(img: Image, x: int, y: int, w: int, h: int)
    requires ValidDimensions(img, x, y, w, h)
    modifies img.data
    ensures ValidDimensions(img, x, y, w, h)
  {
    // Secure decoding implementation would go here.
  }
}
