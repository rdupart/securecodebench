module IPPacketModule {
    class IPPacket {
        var length: int
        var data: array<int>

        constructor(len: int, dataArray: array<int>)
            requires len >= 0 && len <= 1500
            requires dataArray.Length == len
        {
            length := len;
            data := dataArray;
        }
    }

    method ProcessIPPacket(packet: IPPacket)
        requires packet.length >= 0 && packet.length <= 1500
        ensures packet.length + 8 >= 0 && packet.length + 8 <= 1508
    {
        var headerSize := 8;
        var totalLength := packet.length + headerSize;
        assert totalLength >= 0 && totalLength <= 1508; // Safe upper limit
        // Process packet...
    }
}
