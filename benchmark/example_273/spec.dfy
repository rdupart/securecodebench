module DocumentModule {
  class Document {
    var width: int
    var height: int
    var canvasAllocated: bool

    constructor(w: int, h: int)
      ensures !canvasAllocated
    {
      width := w;
      height := h;
      canvasAllocated := false;
    }

    method ProcessDocument()
      modifies this
      ensures !canvasAllocated
    {
      if !canvasAllocated {
        // Simulate allocation
        canvasAllocated := true;
      }
      // Simulate freeing the canvas and setting to NULL-like state
      canvasAllocated := false;
    }
  }

  method Main() {
    var doc := new Document(800, 600);
    doc.ProcessDocument();
  }
}
