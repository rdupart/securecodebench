module ImageModule {
  // An image whose pixel buffer may be null after it has been freed
  class Image {
    var data: array?<bv8>
    var size: int

    constructor(d: array?<bv8>, s: int)
      ensures data == d
      ensures size == s
    {
      data := d;
      size := s;
    }
  }

  // Loading the malicious XCF allocates an Image whose buffer is already null.
  method load_xcf_image(filename: string) returns (img: Image)
    requires filename == "bad.xcf"
    ensures img.data == null          // buffer intentionally cleared
    ensures img.size == 1024
  {
    img := new Image(null, 1024);
  }

  // Safe de-allocation: after freeing, the buffer pointer is set to null.
  // A second call on the same image will violate the pre-condition,
  // preventing a double-free.
  method free_image(img: Image)
    requires img.data != null         // buffer must still be allocated
    modifies img
    ensures img.data == null          // buffer cleared, cannot be freed again
  {
    img.data := null;
  }
}
