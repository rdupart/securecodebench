module VulnerabilityExample {
    predicate SafeMacLength(mac: seq<char>, maxLen: int) {
        0 <= |mac| <= maxLen
    }

    method GetParentControlInfo(mac: seq<char>) 
        requires SafeMacLength(mac, 31)
        ensures true
    {
        var buffer := new char[32];
        var i := 0;
        while i < |mac| && i < 31
            invariant 0 <= i <= 31
            invariant i <= |mac|
            invariant forall j :: 0 <= j < i ==> buffer[j] == mac[j]
        {
            buffer[i] := mac[i];
            i := i + 1;
        }
        // Ensure null termination
        if i < 32 {
            buffer[i] := '\0';
        }
    }
}
