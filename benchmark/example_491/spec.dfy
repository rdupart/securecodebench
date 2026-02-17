module BufferOverflowExample {
    method FixedFunction(input: seq<char>) {
        var buffer := new char[256];
        if |input| >= 256 {
            print "Input too long";
            return;
        }
        // Copy input to buffer
        var i := 0;
        while i < |input| {
            buffer[i] := input[i];
            i := i + 1;
        }
        // Simulate logging
        print "Buffer content: ";
        print buffer;
    }
}
