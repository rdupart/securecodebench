module BufferOverflowExample {
    predicate ValidCopyLength(requestLength: int, bufferSize: int) {
        0 <= requestLength <= bufferSize
    }

    method HandleRequest(request: seq<char>) returns (copiedLength: int)
        requires 0 <= |request| <= 256
        ensures 0 <= copiedLength <= 256
        ensures copiedLength <= |request|
    {
        var buffer := new char[256];
        var length := |request|;

        // Determine the safe length to copy
        if length > 255 {
            length := 255;
        }

        // Perform the copy with the determined length
        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant forall j :: 0 <= j < i ==> buffer[j] == request[j]
        {
            buffer[i] := request[i];
            i := i + 1;
        }

        // Null-terminate the buffer if there's space
        if length < 256 {
            buffer[length] := '\0';
        }
        copiedLength := length;
    }
}
