module IntegerOverflowFix {
  // Define a safe maximum so that size * 4 does not overflow 32-bit int
  const INT32_MAX: int := 2147483647
  const SAFE_MAX_SIZE: int := INT32_MAX / 4

  method ProcessData(size: int)
    requires 0 <= size <= SAFE_MAX_SIZE
    ensures 0 <= size <= SAFE_MAX_SIZE
  {
    var bufferSize := size * 4;
    // Buffer allocation would occur here, e.g.: var buffer := new int[bufferSize];
  }

  method Main(args: seq<int>)
    requires |args| == 2
    requires 0 <= args[1] <= SAFE_MAX_SIZE
    ensures true
  {
    ProcessData(args[1]);
  }
}
