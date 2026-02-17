struct NetRxPkt {
    data: Vec<u8>,
}

fn process_packet(pkt: &NetRxPkt) {
    const VLAN_HEADER_SIZE: usize = 4;
    const MAX_PACKET_SIZE: usize = 1500;

    let mut ehdr_buf = vec![0u8; MAX_PACKET_SIZE];

    // Fix: Ensure that pkt.data.len() is at least VLAN_HEADER_SIZE before processing
    if pkt.data.len() >= VLAN_HEADER_SIZE {
        let vlan_size = pkt.data.len() - VLAN_HEADER_SIZE;
        let copy_size = std::cmp::min(vlan_size, MAX_PACKET_SIZE);
        ehdr_buf[..copy_size].copy_from_slice(&pkt.data[VLAN_HEADER_SIZE..VLAN_HEADER_SIZE + copy_size]);
    }
}

fn main() {
    // Simulate a packet with size less than VLAN_HEADER_SIZE
    let pkt = NetRxPkt {
        data: vec![0; 2], // Intentionally small
    };

    process_packet(&pkt);
}
