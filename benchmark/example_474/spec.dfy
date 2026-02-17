module ExcelVulnerability {
    method ProcessData(input: seq<char>) 
        requires |input| >= 0
        ensures true
    {
        var buffer := new char[64];
        var len := if |input| < 63 then |input| else 63;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant i <= 63
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        if i < 64 {
            buffer[i] := '\0'; // Null terminate
        }
    }
}
