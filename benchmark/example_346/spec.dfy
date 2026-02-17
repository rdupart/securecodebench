module BufferOverflowExample {
    predicate SafeCopy(src_len: int, buf_size: int) {
        0 <= src_len <= buf_size
    }

    method ProcessRpcRequest(request: seq<char>) returns (copied: int)
        requires |request| >= 0
        ensures SafeCopy(copied, 256)
        ensures copied <= |request|
    {
        var buffer := new char[256];
        var length: int;

        if |request| < 256 {
            length := |request|;
        } else {
            length := 255; // Prevent overflow
        }

        // Copy request to buffer
        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant (forall j :: 0 <= j < i ==> buffer[j] == request[j])
        {
            buffer[i] := request[i];
            i := i + 1;
        }
        buffer[length] := '\0'; // Null-terminate
        copied := length;
    }
}
