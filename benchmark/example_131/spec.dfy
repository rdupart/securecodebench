module SkCanvasModule {
  class SkCanvas {
    var width: int
    var height: int
    var canvas: int // 0 means freed, non-zero means allocated

    constructor(w: int, h: int, c: int)
      requires c == 0 || c == 1
      ensures width == w && height == h && canvas == c
    {
      width := w;
      height := h;
      canvas := c;
    }

    method FreeCanvas() 
      modifies this
      ensures canvas == 0
    {
      canvas := 0; // Mark as freed and invalidate canvas
    }

    method UseCanvas() returns (result: int)
      requires canvas != 0
      ensures result == width
    {
      return width; // Safe to use only if canvas is allocated
    }
  }

  method ProcessDocument(doc: string)
    requires doc != ""
  {
    var canvas := new SkCanvas(0, 0, 1); // 1 means allocated
    canvas.FreeCanvas(); // Free the canvas
    // After freeing, canvas is not used, preserving the security property
  }
}
