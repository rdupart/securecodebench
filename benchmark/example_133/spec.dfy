module ResourceModule {
  class Resource {
    var data: int

    constructor(d: int)
    {
      data := d;
    }

    method Process() 
      modifies this
      ensures data == -1 // Resource has been "freed"
    {
      if data != -1 {
        data := -1; // Mark as freed to prevent double free
      }
    }
  }

  method Main() {
    var res := new Resource(100);
    res.Process();
  }
}
