module EXIFProperty {
  const SAFE_COMPONENT_LIMIT: int := 2147483647 / 4

  predicate SafeComponentCount(componentCount: int) {
    0 <= componentCount && componentCount <= SAFE_COMPONENT_LIMIT
  }

  method GetEXIFProperty(componentCount: int) returns (success: bool)
    requires SafeComponentCount(componentCount)
    ensures success ==> SafeComponentCount(componentCount)
  {
    success := true; // Allocation is safe since the precondition guarantees it
  }
}
