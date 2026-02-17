module DocumentProcessing {
    method ProcessDocument(doc: seq<char>) returns (processed: array<char>)
        requires |doc| >= 0
        ensures processed.Length == 256
        ensures forall i :: 0 <= i < |doc| && i < 255 ==> processed[i] == doc[i]
        ensures |doc| > 255 ==> processed[255] == '\0'
        ensures |doc| <= 255 ==> processed[|doc|] == '\0'
    {
        var buffer := new char[256];
        var len := if |doc| > 255 then 255 else |doc|;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant forall j :: 0 <= j < i ==> buffer[j] == doc[j]
        {
            buffer[i] := doc[i];
            i := i + 1;
        }
        buffer[i] := '\0'; // Ensure null-termination
        processed := buffer;
    }
}
