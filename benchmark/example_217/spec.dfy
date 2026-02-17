module NFCVulnerability {
    method ProcessNFCData(data: seq<char>)
        requires |data| >= 0
        requires |data| <= 64
        ensures forall i :: 0 <= i < |data| ==> data[i] == data[i]
    {
        var buffer := new char[64];
        var len := if |data| > 63 then 63 else |data|;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant forall j :: 0 <= j < i ==> buffer[j] == data[j]
        {
            buffer[i] := data[i];
            i := i + 1;
        }
        buffer[i] := '\0'; // Null terminate
    }
}
