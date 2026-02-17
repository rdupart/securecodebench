module NTPPacket {
    class Packet {
        var packet_type: int
        var length: int
        var data: seq<int>

        constructor(t: int, l: int, d: seq<int>) {
            packet_type := t;
            length := l;
            data := d;
        }
    }

    method ProcessPacket(pkt: Packet)
        requires pkt.packet_type != 0 || |pkt.data| > 0
    {
        if pkt.packet_type == 0 {
            // Process data safely
            var payload := pkt.data;
            // Assume further processing here
        }
    }
}
