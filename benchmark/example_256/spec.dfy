module DoubleFreeExample {
  class Resource {
    var data: int

    constructor(d: int)
      ensures data == d
    {
      data := d;
    }
  }

  method FixedDoubleFreeExample() 
  {
    var res: Resource? := new Resource(42);
    // Free the resource by nullifying the pointer to prevent double free
    res := null;
  }
}
