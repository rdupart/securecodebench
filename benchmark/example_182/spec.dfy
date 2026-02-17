module MXITProtocol {
    method HandleMXITMessage(message: seq<char>) 
        requires |message| >= 0
        ensures true
    {
        var buffer := new char[64];
        var len := if |message| < 64 then |message| else 64;

        var i := 0;
        while i < len
            invariant 0 <= i <= len
            invariant forall j :: 0 <= j < i ==> buffer[j] == message[j]
        {
            buffer[i] := message[i];
            i := i + 1;
        }
        
        // Ensure null-termination if there's space
        if i < 64 {
            buffer[i] := '\0';
        }
    }
}
