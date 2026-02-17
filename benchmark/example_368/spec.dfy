module PacketHexdump {
    method PacketHexdump(data: seq<int>, len: int)
        requires 0 <= len <= |data|
        ensures true
    {
        var i := 0;
        while i < len
            invariant 0 <= i <= len
        {
            if i % 16 == 0 {
                // Print new line
            }
            // Print byte data[i]
            i := i + 1;
        }
    }
}
