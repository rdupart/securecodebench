module CVE_2016_1516 {
  class Image {
    // The image buffer can be either a valid array or null
    var data: array?<int>

    constructor()
      ensures data == null
    {
      data := null;
    }

    // Allocates a temporary buffer and then releases it safely by nulling the pointer
    method ProcessImage()
      modifies this
      ensures data == null
    {
      data := new int[10];
      // ... image processing would occur here ...
      data := null; // prevent any subsequent "free" from acting on the same buffer
    }
  }

  method Main() {
    var img := new Image();
    img.ProcessImage();
  }
}
