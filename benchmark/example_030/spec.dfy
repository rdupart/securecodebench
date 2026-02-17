module RebootTimer {
    method SetRebootTimer(rebootTime: seq<char>)
        requires |rebootTime| >= 0
        requires |rebootTime| <= 255
        ensures true
    {
        var buffer := new char[256];
        var len := |rebootTime|;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant forall j :: 0 <= j < i ==> buffer[j] == rebootTime[j]
        {
            buffer[i] := rebootTime[i];
            i := i + 1;
        }
        buffer[i] := '\0'; // Null-terminate
    }
}
