module IntegerOverflowExample {
    method ProcessDirFile(size: nat) returns (buffer: array<int>)
        requires size <= (maxBufferSize() / 1024)
        ensures buffer.Length == size * 1024
    {
        var buffer_size := size * 1024;

        // Allocate buffer of size buffer_size
        buffer := new int[buffer_size];

        // Initialize buffer
        var i: int := 0;
        while i < buffer_size
            invariant 0 <= i <= buffer_size
            invariant buffer.Length == buffer_size
        {
            buffer[i] := 0;
            i := i + 1;
        }
    }

    function maxBufferSize(): nat {
        2147483647 // Maximum value for a 32-bit signed integer
    }
}
