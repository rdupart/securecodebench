module IntegerOverflowExample {
  const MaxInt: int := 2147483647

  // We require size to be at most MaxInt - 10 to avoid overflow in size + 10
  method SafeFunction(size: int)
    requires 0 <= size <= MaxInt - 10
    ensures true  // Trivial postcondition
  {
    var index := size + 10;
    var arr := new int[index];   // Safe allocation

    var i := 0;
    while i < arr.Length
      invariant 0 <= i <= arr.Length
    {
      arr[i] := i; // Safe access
      i := i + 1;
    }
  }
}
