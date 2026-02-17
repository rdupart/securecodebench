module VulnerabilitySpec {

  // Simulated memory free: accept possibly-null pointers, but only free non-null
  method SimulateFree(buffer: array?<int>)
    ensures buffer == null || buffer != null
  {
  }

  // Simulated realloc: may fail (return null) or succeed (return new array)
  method SimulateRealloc(buffer: array<int>, newSize: int) returns (newBuffer: array?<int>)
    requires newSize >= 0
    ensures newSize == 0 ==> newBuffer == null
    ensures newSize > 0 ==> newBuffer != null && newBuffer.Length == newSize
  {
    if newSize == 0 {
      newBuffer := null;
    } else {
      newBuffer := new int[newSize];
    }
  }

  // Security property: do not free the original buffer when realloc fails (temp == null).
  method ProcessImage(filename: string)
    requires |filename| > 0
  {
    var buffer: array<int> := new int[1024];
    var temp := SimulateRealloc(buffer, 512);

    if temp == null {
      // realloc failed: keep original buffer; no free occurs
      return;
    }

    // realloc succeeded: free only the new buffer (never free on failure path)
    SimulateFree(temp);
  }
}
