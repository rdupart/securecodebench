module HyprlofsIoctl {
  predicate ValidEntries(count: int, length: int) {
    0 <= count <= length
  }

  method HyprlofsIoctl(fd: int, request: int, count: int, entries: array<int>) returns (result: int)
    requires 0 <= count <= 1024
    ensures result == 0 || result == -1
    ensures (count <= entries.Length ==> result == 0) && (count > entries.Length ==> result == -1)
  {
    if count > entries.Length {
      return -1;
    }
    return 0;
  }
}
