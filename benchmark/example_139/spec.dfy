module AsfWritePacket {
    method WritePacket(pts: int) returns (total_size: int)
        requires 0 <= pts <= 0xFFFFFFFF // Ensures pts is within the range of a 32-bit unsigned integer
        ensures 0 <= total_size <= 0xFFFFFFFF
        ensures pts <= 0xFFFFFFFF - 100 ==> total_size == pts + 100
        ensures pts > 0xFFFFFFFF - 100 ==> total_size == pts // Overflow case
    {
        var packet_size := 100;
        if pts > 0xFFFFFFFF - packet_size {
            // Handle overflow case
            total_size := pts; // No addition performed
        } else {
            total_size := pts + packet_size;
        }
    }
}
