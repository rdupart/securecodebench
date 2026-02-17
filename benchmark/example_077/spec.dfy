module BufferOverflowExample {
    method SafeFunction(input: seq<char>) {
        var buffer := new char[64];
        if |input| >= 64 {
            print "Input too long!";
            return;
        }
        // Copy input to buffer
        var i := 0;
        while i < |input| {
            buffer[i] := input[i];
            i := i + 1;
        }
        print "Buffer content: ";
        print buffer;
    }
}
