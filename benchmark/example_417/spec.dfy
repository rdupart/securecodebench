module ImageProcessing {
  class Image {
    var width: int
    var height: int
    var data: seq<int>

    constructor (w: int, h: int, d: seq<int>)
      requires 0 <= w
      requires 0 <= h
      requires |d| == w * h
      ensures width == w
      ensures height == h
      ensures data == d
    {
      width := w;
      height := h;
      data := d;
    }
  }

  predicate ValidImage(img: Image?)
    reads img
  {
    img != null &&
    0 <= img.width &&
    0 <= img.height &&
    |img.data| == img.width * img.height
  }

  method ProcessImage(img: Image?) returns (len: int)
    requires ValidImage(img)
    ensures len == img.width * img.height
    ensures len >= 0
  {
    len := img.width * img.height;
    assert len >= 0;
  }
}
