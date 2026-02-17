module HevcWriteFrame {
  method HevcWriteFrame(width: int, height: int, data: seq<int>)
    requires width > 0 && height > 0
    requires |data| == width * height
  {
    var size := width * height;
    if size <= 0 {
      // Safety check: if size is not positive, do not proceed
      return;
    }

    var buffer := new int[size];
    copy_CTB_to_hv(data, buffer, size);
    // Further processing of buffer...
  }

  method copy_CTB_to_hv(src: seq<int>, dst: array<int>, size: int)
    requires |src| == size
    requires dst.Length == size
    modifies dst
    ensures forall i :: 0 <= i < size ==> dst[i] == src[i]
  {
    var i := 0;
    while i < size
      invariant 0 <= i <= size
      invariant forall j :: 0 <= j < i ==> dst[j] == src[j]
    {
      dst[i] := src[i];
      i := i + 1;
    }
  }
}
