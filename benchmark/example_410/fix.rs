struct Packet {
    packet_type: i32,
    length: usize,
    data: Option<Vec<u8>>,
}

fn process_packet(pkt: &Packet) {
    if pkt.packet_type == 0 { // Assume type 0 is a crypto-NAK
        if pkt.data.is_none() {
            eprintln!("Error: Null data pointer in crypto-NAK packet");
            return; // Early return to avoid dereferencing null
        }
        let payload = pkt.data.as_ref().unwrap(); // Safe unwrap
        println!("Processing crypto-NAK with length: {}", pkt.length);
        for byte in payload.iter() {
            print!("{:02x} ", byte);
        }
        println!();
    }
}

fn main() {
    let pkt = Packet {
        packet_type: 0, // crypto-NAK
        length: 5,
        data: None, // Simulating null pointer
    };

    process_packet(&pkt);
}
