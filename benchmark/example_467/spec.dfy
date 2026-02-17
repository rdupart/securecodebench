module BufferOverflowExample {
    method HandleRequest(page: seq<int>) returns (length: int)
        requires |page| >= 0
        ensures 0 <= length <= 64
        ensures length <= |page|
    {
        var buffer := new int[64];
        length := if |page| < 64 then |page| else 64;

        var i := 0;
        while i < length
            invariant 0 <= i <= length <= 64
            invariant forall j :: 0 <= j < i ==> buffer[j] == page[j]
            decreases length - i
        {
            buffer[i] := page[i];
            i := i + 1;
        }
        // Null-terminate if there's space
        if length < 64 {
            buffer[length] := 0;
        }
    }
}
