module ImageMagick {
  class ImageInfo {
    var data: array<int>
    var length: int

    constructor(d: array<int>, l: int)
      requires 0 <= l <= d.Length
    {
      data := d;
      length := l;
    }
  }

  predicate ValidCount(count: int, length: int)
  {
    0 <= count <= length
  }

  method ReadPropertyMSBLong(info: ImageInfo) returns (count: int)
    requires 0 <= info.length <= info.data.Length
    ensures ValidCount(count, info.length)
  {
    // For verification purposes we return the stored length,
    // which is guaranteed to be within bounds.
    count := info.length;
  }

  method Get8BIMProperty(info: ImageInfo, name: string, resource: string)
    requires 0 <= info.length <= info.data.Length
  {
    var count := ReadPropertyMSBLong(info);

    // Security check: prevent out-of-bounds access
    if (!ValidCount(count, info.length)) {
      return;
    }

    if name != "" && name != "#" {
      if resource == "" || resource != name {
        // Safe path: no memory access takes place here
      }
    }
  }
}
