module BufferOverflowExample {
    method FixedFunction(size: int)
        requires size >= 0
    {
        var buffer := new char[size + 1];
        var i := 0;
        while i < size
            invariant 0 <= i <= size
            invariant buffer.Length == size + 1
        {
            buffer[i] := 'A';
            i := i + 1;
        }
        buffer[size] := '\0'; // Null-terminate the string
        // Note: Printing arrays directly is not supported in Dafny, so we skip printing
    }
}
