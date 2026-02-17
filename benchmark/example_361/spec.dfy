module CPStrips {
    method cpStrips(numStrips: int, bytecounts: seq<int>)
        requires 0 <= numStrips <= |bytecounts|
        ensures true
    {
        var i := 0;
        while i < numStrips
            decreases numStrips - i
            invariant 0 <= i <= numStrips
            invariant 0 <= i <= |bytecounts|
        {
            assert 0 <= i < |bytecounts|; // Ensure i is within bounds
            if bytecounts[i] < 0 {
                return;
            }
            // Simulate processing
            i := i + 1;
        }
    }
}
