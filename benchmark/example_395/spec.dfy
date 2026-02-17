module PacketProcessing {
    predicate ValidPacketLength(length: int) {
        length >= 4
    }

    method ProcessPacket(packet: array<bv8>, length: int)
        requires length == packet.Length
        requires ValidPacketLength(length)
        ensures ValidPacketLength(length)
    {
        var data_length := length - 4;

        // Allocate a new array safely
        var data := new bv8[data_length];
        // Assume memcpy is safe here
    }
}
