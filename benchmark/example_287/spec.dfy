module ProcessData {
    method ProcessData(size: int)
        requires size > 0 // Ensure size is greater than 0 to avoid underflow
        ensures 0 <= size - 1 // Ensure buffer_size is non-negative
    {
        var buffer_size := size - 1;
        var buffer := new char[buffer_size]; // Allocate buffer

        // Simulate data processing
        var i := 0;
        while i < buffer_size
            invariant 0 <= i <= buffer_size
        {
            buffer[i] := 'A'; // Fill buffer with 'A'
            i := i + 1;
        }

        print "Processed ", buffer_size, " bytes\n";
    }
}
