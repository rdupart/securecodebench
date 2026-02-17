use std::io;

fn handle_request(input: &str) {
    let mut buffer = [0u8; 64]; // Fixed buffer size
    let bytes = input.as_bytes();
    let len = std::cmp::min(bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = 0; // Null-terminate
    println!("Processed request: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <input>");
    handle_request(&input);
}
