module CVE_2016_0099 {
    predicate SafeCopy(inputLength: int, bufferSize: int) {
        0 <= inputLength <= bufferSize
    }

    method SafeFunction(input: seq<char>) returns (copied: int)
        requires |input| >= 0
        ensures SafeCopy(copied, 256)
        ensures copied <= |input|
    {
        var bufferSize := 256;
        if |input| < bufferSize {
            copied := |input|;
        } else {
            copied := bufferSize;
        }

        // Simulate safe copying of input to buffer
        var buffer := new char[bufferSize];
        var i := 0;
        while i < copied
            invariant 0 <= i <= bufferSize
            invariant i <= copied
        {
            buffer[i] := input[i];
            i := i + 1;
        }
    }
}
