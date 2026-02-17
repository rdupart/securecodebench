module IntegerUnderflowFix {
    method ProcessData(size: int)
        requires 0 < size <= 10
        ensures true
    {
        var buffer := new char[10];
        
        // Fill buffer safely
        var i := 0;
        while i < size
            invariant 0 <= i <= size
            invariant size <= 10
            invariant 0 <= i <= 10
        {
            buffer[i] := 'A';
            i := i + 1;
        }
    }
}
