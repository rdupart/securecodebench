module PPTPServer {
    method HandlePPTPServer(ip1: seq<int>) returns (buffer: array<int>)
        requires |ip1| >= 0
        ensures buffer.Length == 64
        ensures forall i :: 0 <= i < |ip1| && i < 63 ==> buffer[i] == ip1[i]
        ensures forall i :: |ip1| <= i < 63 ==> buffer[i] == 0
        ensures buffer[63] == 0
    {
        buffer := new int[64];
        var len := if |ip1| < 63 then |ip1| else 63;
        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant forall j :: 0 <= j < i ==> buffer[j] == ip1[j]
            decreases len - i
        {
            buffer[i] := ip1[i];
            i := i + 1;
        }
        while i < 63
            invariant len <= i <= 63
            invariant forall j :: 0 <= j < len ==> buffer[j] == ip1[j]
            invariant forall j :: len <= j < i ==> buffer[j] == 0
            decreases 63 - i
        {
            buffer[i] := 0;
            i := i + 1;
        }
        buffer[63] := 0;
    }
}
