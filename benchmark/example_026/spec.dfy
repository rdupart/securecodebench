module TouchController {
    method TouchControllerFunction(input: seq<char>) {
        var buffer := new char[64];
        if |input| >= 64 {
            // Input too long, do not copy
            return;
        }
        // Copy input to buffer (unsafe operation)
        var i := 0;
        while i < |input| {
            buffer[i] := input[i];
            i := i + 1;
        }
    }
}
