use std::io::{self, Write};

fn fixed_function(input: &str) {
    let mut buffer = [0u8; 64]; // Fixed size buffer
    let bytes = input.as_bytes();
    let len = bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = 0; // Ensure null-termination
    println!("Buffer content: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <input>", args[0]);
        return;
    }
    fixed_function(&args[1]);
}
