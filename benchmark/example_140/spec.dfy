module IntegerOverflowExample {
  method ProcessData(size: nat)
    requires size <= (2147483647 / 4) // Prevent integer overflow when calculating buffer size
    ensures true
  {
    // Calculate buffer_size without overflow (assuming sizeof(int) == 4)
    var buffer_size := size * 4;
    var buffer := new int[buffer_size];

    var i := 0;
    while i < size
      invariant 0 <= i <= size
      invariant size == 0 || i < buffer_size
    {
      // The invariant size == 0 || i < buffer_size guarantees that, 
      // when size > 0, we are indexing within bounds.
      buffer[i] := i;
      i := i + 1;
    }

    print "Processed ", size, " elements\n";
  }
}
