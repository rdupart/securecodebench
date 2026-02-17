module CVE_2020_14361 {
    method SafeFunction(size: int)
        requires size > 1
        ensures size - 1 > 0
    {
        var allocation_size := size - 1;
        var buffer := new int[allocation_size];

        // Fill the buffer safely
        for i := 0 to allocation_size - 1
            invariant 0 <= i < allocation_size
            invariant forall j :: 0 <= j < i ==> buffer[j] == 65
        {
            buffer[i] := 65; // ASCII 'A'
        }
    }
}
