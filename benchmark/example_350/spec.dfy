module BufferOverflowExample {
    method HandleRequest(request: seq<char>) {
        var buffer := new char[256];
        if |request| > 256 {
            print "Error: Request too long";
            return;
        }
        // Copy request to buffer (unsafe operation)
        var i := 0;
        while i < |request| {
            buffer[i] := request[i];
            i := i + 1;
        }
        print "Request handled: ", buffer;
    }
}
