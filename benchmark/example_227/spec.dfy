module AuthChallenge {
    method ProcessAuthChallenge(challenge: seq<char>)
        requires |challenge| <= 128
        ensures true
    {
        var buffer := new char[128];
        var i := 0;
        while i < |challenge|
            invariant 0 <= i <= |challenge|
            invariant forall j :: 0 <= j < i ==> buffer[j] == challenge[j]
        {
            buffer[i] := challenge[i];
            i := i + 1;
        }
        print "Processed challenge: ", buffer[..|challenge|];
    }
}
