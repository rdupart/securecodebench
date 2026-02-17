module DocumentProcessing {
    method ProcessDocument(doc: seq<char>) {
        var buffer := new char[256];
        var length := |doc|;

        // Ensure that we do not copy more than the buffer can hold
        if length > 255 {
            length := 255;
        }

        // Copying the document to the buffer
        var i := 0;
        while i < length
            decreases length - i
        {
            buffer[i] := doc[i];
            i := i + 1;
        }
        buffer[i] := '\0'; // Null terminate
    }
}
