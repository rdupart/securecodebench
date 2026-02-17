module BufferOverflowExample {
    method ProcessPngData(data: array<int>, length: int)
        requires 0 <= length <= 100
        requires data.Length >= length
        ensures true
    {
        var buffer := new int[length];
        var i := 0;
        while (i < length)
            invariant 0 <= i <= length
            invariant buffer.Length == length
            invariant forall j :: 0 <= j < i ==> buffer[j] == data[j]
        {
            buffer[i] := data[i];
            i := i + 1;
        }
    }
}
