module ImageProcessing {
  // Maximum value representable by a signed 32-bit integer
  const MAX_INT: int := 2147483647

  method ProcessImage(resolutionUnit: int) returns (area: int)
    requires resolutionUnit >= 0
    ensures area >= 0
  {
    var width := 1000;
    var height := 1000;

    if resolutionUnit > 0 {
      // Check for potential overflow before performing multiplication.
      if width <= MAX_INT / height
         && width * height <= MAX_INT / resolutionUnit {
        area := width * height * resolutionUnit;
      } else {
        area := 0; // Unsafe to compute, return safe default.
      }
    } else {
      area := 0;   // Zero resolution yields zero area.
    }

    assert area >= 0; // Discharge the post-condition for the verifier.
  }
}
