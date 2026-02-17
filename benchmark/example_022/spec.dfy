module SNMPBufferOverflow {
  method ProcessSNMPPacket(packet: array<bv8>, length: int) returns (buffer: array<bv8>)
    requires 0 <= length <= packet.Length
    requires length <= 512
    ensures buffer.Length == 512
    ensures forall i :: 0 <= i < length ==> buffer[i] == packet[i]
  {
    buffer := new bv8[512];
    var i := 0;
    while i < length
      invariant 0 <= i <= length
      invariant forall j :: 0 <= j < i ==> buffer[j] == packet[j]
    {
      buffer[i] := packet[i];
      i := i + 1;
    }
  }
}
