module DHCPVulnerability {
    method ProcessDHCPPacket(packet: string) {
        var message := "";
        message := packet; // Unsafe assignment
        print message;
    }

    method Main() {
        var craftedPacket := "%x%x%x%x"; // Unsafe input
        ProcessDHCPPacket(craftedPacket);
    }
}
