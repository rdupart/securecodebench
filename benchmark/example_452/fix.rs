use std::io::{self, Write};

fn process_request(input: &str) {
    let mut buffer = [0u8; 256];
    let input_bytes = input.as_bytes();
    let len = std::cmp::min(input_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&input_bytes[..len]);
    buffer[len] = 0; // Null-terminate
    println!("Processed request: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <input>", args[0]);
        std::process::exit(1);
    }
    process_request(&args[1]);
}
