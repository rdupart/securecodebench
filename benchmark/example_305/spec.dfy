module MP4_EIA608 {
    method Convert(data: array<int>, size: int) 
        requires size >= 4
        requires data.Length == size
        ensures 0 <= size - 4
    {
        var output_size := size - 4;
        assert output_size >= 0; // Prevent underflow
        // Further implementation...
    }
}
