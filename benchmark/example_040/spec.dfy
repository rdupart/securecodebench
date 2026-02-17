module BufferOverflowExample {
    method ExecuteCommand(cmdinput: seq<char>) {
        var buffer := new char[256];
        var length := |cmdinput|;
        if length > 255 {
            length := 255; // Prevent overflow
        }
        // Copy input to buffer
        var i := 0;
        while i < length {
            buffer[i] := cmdinput[i];
            i := i + 1;
        }
        buffer[length] := '\0'; // Null-terminate
    }
}
