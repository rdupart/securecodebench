module MpCheck {
    method mp_check(data: seq<int>) returns (result: int)
        requires |data| >= 2
        requires forall i :: 0 <= i < |data| ==> 0 <= data[i] < 256
        ensures result == -1 ==> (data[0] * 256 + data[1]) * 2 + 2 > |data|
        ensures result == 1 ==> (data[0] * 256 + data[1]) * 2 + 2 <= |data|
    {
        var map_size := data[0] * 256 + data[1];
        if (map_size * 2 + 2 > |data|) {
            return -1;
        }
        return 1;
    }
}
