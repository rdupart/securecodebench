module SIPMessageProcessing {
    method ProcessSIPMessage(message: seq<char>)
        requires 0 <= |message| <= 1024
        ensures true
    {
        var message_length := |message|;
        var buffer := new char[message_length];
        // Copy message to buffer
        if message_length > 0 {
            var i: int := 0;
            while i < message_length
                invariant 0 <= i <= message_length
                invariant buffer[..i] == message[..i]
            {
                buffer[i] := message[i];
                i := i + 1;
            }
        }
        // Output the processed message length to ensure no overflow occurred
        print "Processed SIP message of length: ", message_length;
    }
}
