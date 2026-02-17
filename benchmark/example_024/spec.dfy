module BmpDecoder {
  const headerSize: int := 54

  predicate ValidBmpSize(bmpSize: int)
  {
    bmpSize >= headerSize
  }

  method ReadData(bmpData: array<int>, bmpSize: int)
    requires ValidBmpSize(bmpSize)
    requires bmpData.Length >= bmpSize
    ensures ValidBmpSize(bmpSize) ==> (forall i :: headerSize <= i < bmpSize ==> bmpData[i] == bmpData[i])
  {
    // Intentionally empty: the specification focuses on the preconditions and postconditions.
  }
}
