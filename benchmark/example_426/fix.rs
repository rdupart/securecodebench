fn process_dhcp_packet(packet: &str) {
    let message = format!("{}", packet); // Safe formatting
    println!("DHCP Message: {}", message);
}

fn main() {
    let crafted_packet = "Valid DHCP Message"; // Safe input
    process_dhcp_packet(crafted_packet);
}
