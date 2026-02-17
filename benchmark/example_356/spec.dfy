module IdnaExample {
    method idna_to_ascii_4i(input: seq<char>) returns (output: array<char>)
        requires |input| >= 0
        ensures output.Length == 32
        ensures |input| < 64 ==> (forall i :: 0 <= i < |input| && i < 31 ==> output[i] == input[i])
        ensures |input| < 64 ==> output[if |input| > 31 then 31 else |input|] == '\0'
    {
        var buffer := new char[32];
        if |input| >= 64 {
            return buffer; // Input too long, return empty buffer
        }
        var len := if |input| > 31 then 31 else |input|;
        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[i] := '\0'; // Null terminate
        return buffer;
    }
}
