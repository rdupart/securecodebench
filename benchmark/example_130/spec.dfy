module EPTImage {
  class Image {
    var data: array?<bv8>
    var length: int

    constructor(d: array<bv8>, l: int)
      requires d.Length > 0
      ensures data != null && data.Length == d.Length
    {
      data := d;
      length := l;
    }
  }

  method WriteEPTImage(filename: string, image: Image)
    requires image.data != null
    requires image.data.Length > 0
    modifies image
    ensures image.data == null
  {
    // After writing, prevent use-after-free by nulling the pointer
    image.data := null;
  }
}
