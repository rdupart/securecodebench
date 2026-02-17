fn asf_write_packet(pts: u32) {
    let packet_size: u32 = 100; // Fixed packet size
    let mut total_size: u32 = 0;

    // Check for potential overflow before adding
    if pts > u32::MAX - total_size {
        eprintln!("Error: Integer overflow detected!");
        return;
    }

    total_size += pts; // Safe addition now

    // Write packet to output (simulated)
    println!("Writing packet with total size: {}", total_size);
}

fn main() {
    // Simulate a crafted PTS value that could cause overflow
    asf_write_packet(u32::MAX); // This will now be handled safely
}
