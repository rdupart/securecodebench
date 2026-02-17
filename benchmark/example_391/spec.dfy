module mDNSParser {

  // Safety condition: the decoded 16-bit RDLENGTH (bytes 10,11) fits in the packet.
  predicate RDLENGTHWithinPacket(packet: array<int>, packetLength: int)
    reads packet
  {
    0 <= packetLength <= packet.Length
    && 12 <= packetLength
    && 0 <= packet[10] < 256
    && 0 <= packet[11] < 256
    && packet[10] * 256 + packet[11] <= packetLength - 12
  }

  method ParseMDNSPacket(packet: array<int>, packetLength: int) returns (rdataLength: int)
    requires RDLENGTHWithinPacket(packet, packetLength)
    ensures 0 <= rdataLength <= packetLength - 12
  {
    rdataLength := packet[10] * 256 + packet[11];
  }
}
