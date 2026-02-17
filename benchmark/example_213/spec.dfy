module PDFProcessor {
    method ProcessPDF(pdfData: seq<char>) returns (processedLength: int)
        requires |pdfData| >= 0
        ensures 0 <= processedLength <= 256
        ensures processedLength <= |pdfData|
    {
        var buffer := new char[256];
        var length := if |pdfData| > 256 then 256 else |pdfData|;

        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant forall j: int :: 0 <= j < i ==> buffer[j] == pdfData[j]
        {
            buffer[i] := pdfData[i];
            i := i + 1;
        }

        // Null-terminate the buffer if there is space
        if length < 256 {
            buffer[length] := '\0';
        }

        processedLength := length;
    }
}
