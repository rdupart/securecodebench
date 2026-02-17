struct StellarisEnet {
    buffer: [u8; 1500],
}

impl StellarisEnet {
    fn receive(&mut self, packet: &[u8]) {
        if packet.len() > self.buffer.len() {
            eprintln!("Packet size {} exceeds maximum allowed size {}", packet.len(), self.buffer.len());
            return; // Early return to prevent buffer overflow
        }
        self.buffer[..packet.len()].copy_from_slice(packet);
    }
}

fn main() {
    let mut enet = StellarisEnet { buffer: [0; 1500] };
    let large_packet = vec![b'A'; 1600]; // Simulate a large packet
    enet.receive(&large_packet); // Call with oversized packet
}
