module ImageProcessing {

  class ImageComponent {
    var data: array<int>
    var width: int
    var height: int

    constructor(w: int, h: int)
      requires w >= 0 && h >= 0
      ensures width == w
      ensures height == h
      ensures data.Length == w * h
    {
      width := w;
      height := h;
      data := new int[w * h];
    }

    // Re-initialises the data buffer when its size or allocation is uncertain.
    method EnsureData()
      modifies this
      requires width >= 0 && height >= 0
      ensures data.Length == width * height
    {
      data := new int[width * height];
    }
  }

  class Image {
    var comps: seq<ImageComponent>

    constructor(c: seq<ImageComponent>)
      ensures comps == c
    {
      comps := c;
    }
  }
}
