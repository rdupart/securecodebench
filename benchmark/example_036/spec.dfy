module VulnerabilityExample {
    predicate SafeBindNum(bindnum: seq<char>) {
        0 <= |bindnum| <= 128
    }

    method fromSetIpMacBind(bindnum: seq<char>)
        requires SafeBindNum(bindnum)
        ensures true // No specific postcondition needed for this example
    {
        var buffer := new char[128];
        var i := 0;
        while i < |bindnum| && i < buffer.Length
            invariant 0 <= i <= |bindnum|
            invariant i <= buffer.Length
        {
            buffer[i] := bindnum[i];
            i := i + 1;
        }
        // The following print statement is for demonstration purposes
        // and does not affect the verification
        print "Bind number set to: ", buffer[..i];
    }
}
