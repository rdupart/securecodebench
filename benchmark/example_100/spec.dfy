module UseAfterFreeExample {
  class Image {
    var width: int
    var height: int

    constructor(w: int, h: int)
      ensures width == w
      ensures height == h
    {
      width := w;
      height := h;
    }
  }

  class ImgLoader {
    var img: Image?

    constructor() {
      img := null;
    }

    method FreeImage()
      modifies this
      ensures img == null
    {
      img := null; // Simulate free
    }

    method GetWidthHeightForImage() returns (width: int, height: int)
      requires img != null
      modifies this
      ensures img == null
    {
      width := img.width;
      height := img.height;
      FreeImage();
    }
  }

  method Main() {
    var loader := new ImgLoader();
    loader.img := new Image(100, 200);
    var width, height := loader.GetWidthHeightForImage();
  }
}
