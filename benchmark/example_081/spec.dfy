module MPEG4Processing {
    method ProcessMPEG4Data(data: array<bv8>, length: int)
        requires 0 <= length <= data.Length
        requires length < 256
        ensures forall j :: 0 <= j < length ==> data[j] == old(data[j])
    {
        var buffer := new bv8[256];
        var i: int := 0;
        while i < length
            invariant 0 <= i <= length
            invariant forall j :: 0 <= j < i ==> buffer[j] == data[j]
        {
            buffer[i] := data[i];
            i := i + 1;
        }
        buffer[length] := 0; // Null-terminate
        print "Processed data: ", buffer;
    }
}
