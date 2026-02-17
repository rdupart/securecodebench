module ServiceLocator {
  class ServiceLocatorMsg {
    var reqAllocated: bool
    var respAllocated: bool

    method SendMsg()
      modifies this
      ensures !reqAllocated
      ensures !respAllocated
    {
      // Attempt to allocate req
      reqAllocated := AllocateMemory(128);
      if !reqAllocated {
        // If req fails, ensure resp is also freed/invalid
        respAllocated := false;
        return;
      }

      // Attempt to allocate resp
      respAllocated := AllocateMemory(128);
      if !respAllocated {
        // If resp fails, free req
        reqAllocated := false;
        respAllocated := false;
        return;
      }

      // Simulated message processing...

      // Free both
      reqAllocated := false;
      respAllocated := false;
    }

    method AllocateMemory(size: int) returns (success: bool)
      requires size > 0
      ensures success ==> size > 0
    {
      // Always succeed for simplicity
      success := true;
    }
  }
}
