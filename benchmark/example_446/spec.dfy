module BMPToTIFF {
  const MAX_INT: int := 2147483647

  predicate SafeDimensions(width: int, height: int) {
    0 <= width && 0 <= height && (height == 0 || width <= MAX_INT / height)
  }

  method bmp_to_tiff(width: int, height: int, data: array<int>) returns (success: bool)
    requires SafeDimensions(width, height)
    requires data.Length >= width * height
    ensures success ==> data.Length >= width * height
  {
    var size := width * height;
    if size <= MAX_INT / 4 {
      var buffer := new int[size * 4];
      var i := 0;
      while i < size
        invariant 0 <= i <= size
        invariant buffer.Length == size * 4
      {
        buffer[i * 4] := data[i];
        i := i + 1;
      }
      success := true;
      return;
    }
    success := false;
  }
}
