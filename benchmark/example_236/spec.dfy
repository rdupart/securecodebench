module CavsIdct8Add {

  // A stride is safe for an 8×8 transform iff it is at least 8.
  predicate ValidStride(stride: int)
    reads {}
  {
    stride >= 8
  }

  // Contract for the (fixed) IDCT-add routine.
  // Security property: stride must be >= 8 and dest must have space for 8 rows.
  method cavs_idct8_add_c(block: array<int>, dest: array<int>, stride: int)
    requires block.Length == 64              // exactly one 8×8 block
    requires ValidStride(stride)             // prevents short strides
    requires dest.Length >= stride * 8       // enough space for 8 rows
    modifies dest
  {
    // Implementation omitted; the contract ensures safety.
  }
}
