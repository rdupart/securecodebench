use std::io::{self, Write};

fn fixed_function(input: &str) {
    let mut buffer = [0u8; 64];
    let bytes = input.as_bytes();
    let len = bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = 0; // Ensure null termination
    println!("Buffer content: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let mut input = String::new();
    print!("Enter input: ");
    io::stdout().flush().unwrap();
    io::stdin().read_line(&mut input).unwrap();
    let input = input.trim();
    fixed_function(input);
}
