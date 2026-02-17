module BufferAllocation {
  // Maximum unsigned 32-bit integer
  const MaxUInt: int := 4294967295

  method AllocateBuffer(fragment_size: int, fragments: int) returns (result: int)
    requires fragment_size > 0
    requires fragments > 0
    requires fragment_size <= MaxUInt / fragments
    ensures result == 0
  {
    result := 0;
  }

  method AllocateBufferInvalid(fragment_size: int, fragments: int) returns (result: int)
    requires fragment_size <= 0
      || fragments <= 0
      || (fragments > 0 && fragment_size > MaxUInt / fragments)
    ensures result == -22
  {
    result := -22;
  }
}
