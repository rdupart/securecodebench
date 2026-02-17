fn parse_sing_table(data: &[u8]) {
    let mut buffer = [0u8; 256]; // Fixed-size buffer
    let length = if data.len() > buffer.len() - 1 {
        buffer.len() - 1 // Prevent overflow
    } else {
        data.len()
    };
    buffer[..length].copy_from_slice(&data[..length]); // Safe copy
    buffer[length] = 0; // Null-terminate
    println!("Parsed data: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let long_input = vec![b'A'; 512]; // Simulating long input
    parse_sing_table(&long_input);
}
