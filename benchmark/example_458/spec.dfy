module BufferOverflowSpec {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method HandleRequest(request: seq<char>) returns (handledRequest: seq<char>)
        requires |request| >= 0
        ensures |handledRequest| <= 256
        ensures |handledRequest| <= |request| + 1
    {
        var buffer := new char[256];
        var len := if |request| < 256 then |request| else 255;

        // Copy request to buffer
        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant SafeCopy(i, 256)
        {
            buffer[i] := request[i];
            i := i + 1;
        }
        buffer[len] := '\0'; // Null terminate

        handledRequest := buffer[..len + 1];
    }
}
