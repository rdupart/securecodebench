module PDFProcessor {
    method ProcessPDF(pdf_data: seq<char>) returns (copied: int)
        requires |pdf_data| >= 0
        ensures 0 <= copied <= 256
        ensures copied <= |pdf_data|
    {
        var length := |pdf_data|;
        var buffer := new char[256];

        if length > 255 {
            length := 255; // Truncate to prevent overflow
        }

        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant 0 <= i <= 256
            invariant (forall j :: 0 <= j < i ==> buffer[j] == pdf_data[j])
        {
            buffer[i] := pdf_data[i];
            i := i + 1;
        }
        copied := i;
    }
}
