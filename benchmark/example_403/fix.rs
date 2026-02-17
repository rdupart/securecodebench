fn process_icmpv6_error(packet: &[u8]) {
    const MIN_PACKET_LEN: usize = 40;

    if packet.len() < MIN_PACKET_LEN {
        return; // Minimum length for ICMPv6 header
    }

    let ext_header_len = packet[40]; // Assume this is read from the packet

    // Check for potential underflow
    if ext_header_len as usize > packet.len() - MIN_PACKET_LEN {
        // Handle error: invalid extension header length
        return;
    }

    let new_len = packet.len() - ext_header_len as usize;
    let new_packet = &packet[0..new_len];
    // Process new_packet...
}

fn main() {
    let packet = [0u8; 1280];
    process_icmpv6_error(&packet);
}
