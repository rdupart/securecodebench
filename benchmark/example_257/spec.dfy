module DisplayDriver {
  // Driver avoids double-free by setting buffer to null after Free
  class Driver {
    var buffer: array?<int>  // nullable to model freed/unallocated state

    constructor()
      ensures buffer != null
    {
      buffer := new int[256];
    }

    method Initialize()
      modifies this
      ensures buffer != null
    {
      if buffer == null {
        buffer := new int[256];
      }
    }

    method Free()
      modifies this
      ensures buffer == null
    {
      // Model "free" by dropping the reference; prevents double-free
      buffer := null;
    }
  }

  method Main() {
    var driver := new Driver();
    driver.Initialize();
    driver.Free();
    // A second Free is safe in this model because it just reassigns null
    driver.Free();
  }
}
