fn process_packet(packet: &[u8]) {
    if packet.len() < 4 {
        println!("Packet too short");
        return;
    }

    let data_length = packet.len() - 4;
    if data_length > packet.len() {
        println!("Invalid packet length");
        return;
    }

    let data = &packet[4..];
    let data_slice = &data[..data_length];

    // Process data...
}

fn main() {
    let packet: [u8; 10] = [0, 0, 0, 0, 1, 2, 3, 4, 5, 6];
    process_packet(&packet);
}
