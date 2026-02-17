module StellarisEnet {
  predicate ValidPacketSize(packet_size: int)
  {
    0 <= packet_size <= 1500
  }

  class StellarisEnet {
    var buffer: array<int>

    constructor()
    {
      buffer := new int[1500];
    }

    method Receive(packet: array<int>, packet_size: int)
      requires ValidPacketSize(packet_size)
      requires packet_size <= packet.Length
      requires packet_size <= buffer.Length
      modifies buffer
      ensures forall i :: 0 <= i < packet_size ==> buffer[i] == packet[i]
    {
      var i := 0;
      while i < packet_size
        invariant 0 <= i <= packet_size
        invariant forall j :: 0 <= j < i ==> buffer[j] == packet[j]
      {
        buffer[i] := packet[i];
        i := i + 1;
      }
    }
  }
}
