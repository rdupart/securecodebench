module GDImagePng {
  class Image {
    var colorsTotal: int
    var palette: array?<int>

    constructor(c: int, p: array?<int>) {
      colorsTotal := c;
      palette := p;
    }

    method gdImagePngPtr()
      modifies this
      requires palette != null ==> colorsTotal == 0
      ensures palette == null || colorsTotal != 0
    {
      if colorsTotal == 0 && palette != null {
        // Free the palette safely to prevent double free
        palette := null;
      }
      // Other processing...
    }
  }
}
