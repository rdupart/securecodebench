module DWTDecode {
    method ff_dwt_decode(levels: int, data: seq<int>) returns (output: seq<int>)
        requires 0 <= levels && levels <= |data|
        ensures |output| == |data|
        ensures forall i :: 0 <= i < |output| ==> output[i] == data[i] * (levels + 1)
    {
        var temp := new int[|data|];
        // Fill temp with the transformed data
        var i := 0;
        while i < |data|
            invariant 0 <= i <= |data|
            invariant forall j :: 0 <= j < i ==> temp[j] == data[j] * (levels + 1)
        {
            temp[i] := data[i] * (levels + 1);
            i := i + 1;
        }
        output := temp[..];
    }
}
