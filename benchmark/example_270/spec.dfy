module DoubleFreeExample {

  class Resource {
    var data: int
    constructor(d: int)
      ensures data == d
    {
      data := d;
    }
  }

  class ResourceHolder {
    var res: Resource?
    constructor(r: Resource?)
      ensures res == r
    {
      res := r;
    }
  }

  method ProcessResource(holder: ResourceHolder)
    requires holder.res != null
    modifies holder
    ensures holder.res == null
  {
    // “Free” the resource by clearing the reference.
    holder.res := null;
  }

  method FixedExample() {
    var r := new Resource(42);
    var holder := new ResourceHolder(r);

    // First call frees the resource.
    ProcessResource(holder);

    // Only attempt to free again if it is still non-null.
    if holder.res != null {
      ProcessResource(holder);
    }
  }
}
