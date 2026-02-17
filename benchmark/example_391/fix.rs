fn parse_mdns_packet(packet: &[u8]) {
    if packet.len() < 12 {
        println!("Packet too short");
        return;
    }

    let rdata_length = ((packet[10] as usize) << 8) | (packet[11] as usize); // Extract RDLENGTH
    if rdata_length > packet.len() - 12 { // Correctly check against packet length
        println!("Invalid RDLENGTH");
        return;
    }

    // Accessing RDATA based on RDLENGTH
    let rdata = &packet[12..12 + rdata_length];
    for (i, &byte) in rdata.iter().enumerate() {
        println!("RDATA byte {}: {}", i, byte);
    }
}

fn main() {
    let packet: [u8; 12] = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255]; // RDLENGTH = 255
    parse_mdns_packet(&packet);
}
