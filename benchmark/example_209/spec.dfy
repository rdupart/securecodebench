module LogMessage {
    method LogMessage(message: seq<char>)
        requires 0 <= |message| <= 256
        ensures true // Ensures the method completes without buffer overflow
    {
        var buffer := new char[256];
        var i := 0;
        while i < |message|
            invariant 0 <= i <= |message|
            invariant i <= 256
        {
            buffer[i] := message[i];
            i := i + 1;
        }
        // Log the message (pseudo-logging)
    }
}
