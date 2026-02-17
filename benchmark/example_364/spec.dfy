module TIFFWriteDirectoryTagLongLong8Array {
  method WriteDirectoryTagLongLong8Array(ma: seq<int>, n: int)
      requires 0 <= n <= |ma| // n is within the bounds of ma
  {
    var i := 0;
    while i < n
      invariant 0 <= i <= n
      invariant n <= |ma|
    {
      // Since 0 <= i < n and n <= |ma|, then i < |ma|
      assert i < |ma|;
      print ma[i];
      i := i + 1;
    }
  }
}
