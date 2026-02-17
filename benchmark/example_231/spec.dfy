module CVE_2016_1513 {
    method ProcessMetaAction(data: array<int>, length: int)
        requires 0 <= length <= data.Length
        requires forall i :: 0 <= i < length ==> 0 <= data[i] <= 255
        ensures forall i :: 0 <= i < length ==> data[i] == old(data[i])
    {
        var buffer := new int[256];
        if length > 0 && length <= 256 {
            var i := 0;
            while i < length
                invariant 0 <= i <= length
                invariant forall j :: 0 <= j < i ==> buffer[j] == data[j]
            {
                buffer[i] := data[i];
                i := i + 1;
            }
            if i < 256 {
                buffer[i] := 0; // Null-terminate
            }
        } else {
            // Handle error case
        }
    }
}
