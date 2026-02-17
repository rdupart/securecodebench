module RsaPssSignature {
  class Signature {
    var mask_gen_func: int

    constructor(mgf: int)
      // No preconditions needed: mgf can be any int.
    {
      mask_gen_func := mgf;
    }
  }

  method ProcessSignature(sig: Signature?)
    // No dereferencing of a null pointer because of the explicit check.
  {
    if sig == null {
      return; // Safe exit for NULL signature
    }
    // Here, sig is not null.
    if sig.mask_gen_func != 0 {
      // Processing logic when mask_gen_func is present
      // (Assume some safe processing occurs here.)
    } else {
      // Handling logic when mask_gen_func is absent (i.e., equals 0)
      // (Assume some alternative handling occurs here.)
    }
  }
}
