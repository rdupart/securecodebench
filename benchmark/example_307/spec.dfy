module Ext4Filesystem {
    method ReadExt4Filesystem(buffer: array<int>, size: int)
        requires 0 <= size <= buffer.Length
        modifies buffer
        ensures forall i :: 0 <= i < size ==> buffer[i] == 0
    {
        // Initialize the buffer to zero up to the specified size
        var i := 0;
        while i < size
            invariant 0 <= i <= size
            invariant forall j :: 0 <= j < i ==> buffer[j] == 0
        {
            buffer[i] := 0;
            i := i + 1;
        }
    }
}
