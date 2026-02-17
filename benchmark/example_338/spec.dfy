module Sycc422ToRgb {
  method sycc422_to_rgb(input: array<int>, width: int, height: int) returns (output: array<int>)
    requires input.Length > 0 && width > 0 && height > 0
    requires input.Length >= width * height * 2
    ensures output.Length == width * height * 3
  {
    var outputSize := width * height * 3;
    // Simulate an overflow check as in a bounded machine arithmetic environment.
    if outputSize / 3 != width * height {
      output := new int[0];
      return;
    }

    output := new int[outputSize];
    var i := 0;
    while i < outputSize
      invariant 0 <= i <= outputSize
    {
      output[i] := 0;
      i := i + 1;
    }
  }
}
