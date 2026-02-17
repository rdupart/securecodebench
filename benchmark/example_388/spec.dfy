module AddPseudoheader {
    method AddPseudoheader(buffer: array<int>, buffer_size: int, data_length: int)
        requires 0 <= buffer_size && 0 <= data_length
        requires buffer.Length == buffer_size
        modifies buffer
        ensures forall j :: data_length <= j < buffer_size ==> buffer[j] == 0
    {
        if data_length > buffer_size {
            return; // Prevent underflow
        }
        var remaining_space := buffer_size - data_length;
        // Fill the remaining space with zeros
        var i := data_length;
        while i < buffer_size
            invariant data_length <= i <= buffer_size
            invariant forall j :: data_length <= j < i ==> buffer[j] == 0
        {
            buffer[i] := 0;
            i := i + 1;
        }
    }
}
