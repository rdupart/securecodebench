module SINGTable {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method ParseSINGTable(data: array<int>, length: int)
        requires 0 <= length <= data.Length
        requires SafeCopy(length, 256)
        modifies data
        ensures length <= 256
    {
        var buffer := new int[256];
        var copyLength := if length < 256 then length else 256;
        var i: int := 0;
        while i < copyLength
            invariant 0 <= i <= copyLength
            invariant SafeCopy(copyLength, 256)
        {
            buffer[i] := data[i];
            i := i + 1;
        }
        if copyLength < 256 {
            buffer[copyLength] := 0; // Null-terminate
        }
    }
}
