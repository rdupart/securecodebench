module VulnerabilityExample {

  // A simple wrapper that lets us reason about safe iteration
  class SafeArray {
    var data: seq<int>
    var size: int

    constructor(d: seq<int>)
      requires |d| >= 0
      ensures size == |data|
    {
      data := d;
      size := |d|;
    }

    // Iterate over every element without ever stepping out of bounds
    method ProcessArray()
      requires size == |data|
      ensures true
    {
      // i runs from 0 (inclusive) to size (exclusive)
      for i := 0 to size
        invariant 0 <= i <= size          // loop counter is always within range
        invariant size == |data|          // size remains consistent with data length
      {
        // Safe access: 0 <= i < |data|
        var _ := data[i];
      }
    }
  }
}
