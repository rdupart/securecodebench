module ShockwaveVulnerability {
    method ProcessAssetEntries(data: seq<int>, length: int)
        requires 0 <= length <= |data|
        requires length <= 256
        ensures true
    {
        var buffer := new int[256];
        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant i <= 256
        {
            buffer[i] := data[i];
            i := i + 1;
        }
    }
}
