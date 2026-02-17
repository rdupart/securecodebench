fn process_snmp_packet(packet: &[u8]) {
    const BUFFER_SIZE: usize = 512;

    // Check if packet length exceeds buffer size
    if packet.len() > BUFFER_SIZE {
        println!("Packet too large");
        return;
    }

    // Safe copy into a buffer
    let mut buffer = vec![0u8; BUFFER_SIZE];
    buffer[..packet.len()].copy_from_slice(packet);
    println!("Processed SNMP packet: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let packet = vec![b'A'; 1024]; // Simulated crafted SNMP packet
    process_snmp_packet(&packet);
}
