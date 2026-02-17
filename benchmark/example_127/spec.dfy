module VNCSConnectionST {
  class VNCSConnectionST {
    var fenceData: array?<int>  // may be null
    var fenceDataLen: int

    method fence(flags: int, len: int, data: array?<int>)
      requires len >= 0
      requires data == null || data.Length == len
      modifies this
      ensures fenceDataLen == len
      ensures fenceData == null
    {
      // Enforce memory safety: after "deletion", nullify the pointer
      fenceData := null;
      fenceDataLen := len;
    }
  }
}
