fn process_shockwave_block(data: &[u8]) {
    if data.len() < 4 {
        return; // Not enough data
    }

    // Simulating a fixed-size buffer
    let mut buffer = [0u8; 256];

    // Proper bounds checking before copying
    if data.len() > buffer.len() {
        eprintln!("Error: Input data too large");
        return; // Prevent overflow
    }

    buffer[..data.len()].copy_from_slice(data); // Safe copy
    let output = String::from_utf8_lossy(&buffer[..data.len()]); // Convert to string

    // Process the buffer (omitted for brevity)
    println!("Processed block: {}", output);
}

fn main() {
    // Simulated input
    let crafted_data = vec![b'A'; 300]; // Larger than buffer

    process_shockwave_block(&crafted_data);
}
