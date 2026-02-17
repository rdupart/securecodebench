module LldpPacketValidation {
    method ProcessLldpPacket(packet: seq<int>) 
        requires |packet| >= 4
        ensures |packet| >= 4
    {
        var chassisIdLength := packet[2];
        if 0 <= chassisIdLength && chassisIdLength <= |packet| - 4 {
            // Ensure the slice operation is within bounds
            var buffer := packet[4..4 + chassisIdLength];
        }
    }
}
