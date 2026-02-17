module GD2Fix {
  class ChunkInfo {
    var offset: int
    constructor(o: int)
    {
      offset := o;
    }
  }

  // Prevents integer-overflow-style allocation mistakes by requiring:
  //  - positive element count (ncx*ncy > 0)
  //  - multiplication by a positive element size is reversible (no overflow)
  method FixedFunction(fmt: int, ncx: int, ncy: int) returns (ok: bool)
    requires fmt == 1
    requires ncx >= 0 && ncy >= 0
    ensures ok ==> ncx * ncy > 0
    ensures ok ==> (ncx * ncy) * 1 / 1 == (ncx * ncy)
  {
    var nc := ncx * ncy;
    if nc <= 0 {
      ok := false;
      return;
    }

    var chunkInfoSize := 1;
    var totalSize := chunkInfoSize * nc;

    // Overflow check: totalSize must be positive and reversible.
    if totalSize <= 0 || totalSize / chunkInfoSize != nc {
      ok := false;
      return;
    }

    ok := true;
  }
}
