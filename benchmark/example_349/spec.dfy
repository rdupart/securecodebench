module BufferOverflowExample {
    method HandleRequest(request: seq<char>)
        requires |request| <= 255
        ensures true
    {
        var buffer := new char[256];
        var length := |request|;

        // Copy request to buffer safely
        var i := 0;
        while i < length
            invariant 0 <= i <= length
            invariant forall j: int :: 0 <= j < i ==> buffer[j] == request[j]
        {
            buffer[i] := request[i];
            i := i + 1;
        }
        buffer[i] := '\0'; // Null termination
    }
}
