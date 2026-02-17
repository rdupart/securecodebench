module MemoryRealloc {

  class ZendMmChunk {
    var heap: int

    constructor(h: int)
      ensures heap == h
    {
      heap := h;
    }
  }

  predicate ValidSize(size: int) {
    0 <= size <= 8192
  }

  method FixedRealloc(chunk: ZendMmChunk, info: int, size: int) returns (result: int)
    requires chunk.heap != 0
    requires (info % 2) == 1
    requires ValidSize(size)
    ensures result == chunk.heap
    ensures ValidSize(size)
  {
    result := chunk.heap;
  }
}
