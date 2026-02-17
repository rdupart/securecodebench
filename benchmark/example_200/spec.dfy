module BufferOverflowExample {
    method ProcessData(input: seq<char>) returns (copied: int)
        requires |input| <= 64
        ensures 0 <= copied <= 64
        ensures copied == |input|
    {
        var buffer := new char[64];
        var n := |input|;
        var i := 0;
        while i < n
            invariant 0 <= i <= n
            invariant i <= 64
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        copied := n;
    }
}
