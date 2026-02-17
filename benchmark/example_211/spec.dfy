module PowerPointParser {
    method ParsePowerPoint95(input: seq<char>) returns (output: array<char>)
        requires |input| >= 0
        ensures output.Length == 256
        ensures forall i :: 0 <= i < |input| && i < 255 ==> output[i] == input[i]
        ensures output[if |input| > 255 then 255 else |input|] == '\0'
    {
        var buffer := new char[256];
        var length := if |input| > 255 then 255 else |input|;

        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }
        buffer[length] := '\0'; // Ensure null termination

        output := buffer;
    }
}
