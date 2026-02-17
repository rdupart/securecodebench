use std::io::{self, Write};

fn handle_request(request: &str) {
    let mut buffer = [0u8; 256];
    
    // Copy request safely
    let bytes_to_copy = request.len().min(buffer.len() - 1);
    buffer[..bytes_to_copy].copy_from_slice(&request.as_bytes()[..bytes_to_copy]);
    buffer[bytes_to_copy] = b'\0'; // Null-terminate the buffer
    
    println!("Request handled: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <request>", args[0]);
        std::process::exit(1);
    }
    
    handle_request(&args[1]);
}
