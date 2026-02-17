fn process_data(input: &str) {
    let mut buffer = [0u8; 64];
    // Fixed: Safely copying input with bounds checking
    let bytes = input.as_bytes();
    let len = bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = 0; // Ensuring null termination
    println!("Processed data: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    process_data(&input);
}
