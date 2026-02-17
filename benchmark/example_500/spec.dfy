module VideoBufferModule {
  class VideoBuffer {
    var data: array<int>
    var size: int
    var isFreed: bool

    constructor(d: array<int>, s: int)
      requires s >= 0
      requires d.Length == s
      ensures !isFreed
      ensures data == d
      ensures size == s
    {
      data := d;
      size := s;
      isFreed := false;
    }

    // Safe release: can be invoked at most once
    method Free()
      requires !isFreed          // forbid double free
      modifies this
      ensures isFreed
      ensures data == old(data)  // underlying buffer is unchanged
    {
      isFreed := true;
    }

    method IsFreed() returns (freed: bool)
      ensures freed == isFreed
    {
      freed := isFreed;
    }
  }

  method Main() {
    var arr := new int[1024];
    var buf := new VideoBuffer(arr, 1024);
    buf.Free();
    // A second call to buf.Free() would violate the pre-condition,
    // preventing a double free at verification time.
  }
}
