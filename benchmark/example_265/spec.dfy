module ThumbnailModule {

  // Simple model: data == 0  -> NULL (no allocation)
  //               data != 0  -> valid allocation
  class Thumbnail {
    var data: int  // do not terminate field declaration with ';'

    constructor()
      ensures data == 0
    {
      data := 0;               // initialise to NULL
    }

    // Simulate allocation
    method Allocate()
      modifies this
      requires data == 0        // must currently be NULL
      ensures  data != 0        // now points to valid memory
    {
      data := 1;
    }

    // Simulate free + nullify
    method Free()
      modifies this
      requires data != 0        // must currently be allocated
      ensures  data == 0        // pointer is now NULL
    {
      data := 0;
    }
  }

  method Main()
  {
    var thumb := new Thumbnail();
    thumb.Allocate();
    thumb.Free();               // safe: pointer was nulled
  }
}
