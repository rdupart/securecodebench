module DocumentProcessing {
    method ProcessDocument(input: seq<char>) 
        requires |input| >= 0
        ensures true
    {
        var buffer: array<char> := new char[256];
        var len := if |input| > 255 then 255 else |input|;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant forall j :: 0 <= j < i ==> buffer[j] == input[j]
        {
            buffer[i] := input[i];
            i := i + 1;
        }

        // Ensure null termination
        if i < buffer.Length {
            buffer[i] := '\0';
        }
    }
}
