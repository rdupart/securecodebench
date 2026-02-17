fn process_lldp_packet(packet: &[u8]) {
    if packet.len() < 4 {
        println!("Invalid packet length");
        return;
    }

    let chassis_id_length = packet[2] as usize; // Assume this is the length field
    if chassis_id_length == 0 || chassis_id_length > packet.len() - 4 {
        println!("Invalid ChassisID length");
        return; // Prevent negative or overly large lengths
    }

    let buffer: Vec<u8> = packet[4..4 + chassis_id_length].to_vec(); // Safe copy
}

fn main() {
    let lldp_packet: [u8; 4] = [0x00, 0x01, 0xFF, 0x00]; // Example packet
    process_lldp_packet(&lldp_packet);
}
