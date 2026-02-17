use std::io;

fn handle_request(page: &str) {
    let mut buffer = [0u8; 64]; // Fixed-size buffer
    let bytes_to_copy = std::cmp::min(page.len(), buffer.len() - 1);
    buffer[..bytes_to_copy].copy_from_slice(&page.as_bytes()[..bytes_to_copy]);
    buffer[bytes_to_copy] = 0; // Null-terminate the buffer
    println!("Handled request for page: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <page>", args[0]);
        std::process::exit(1);
    }
    handle_request(&args[1]);
}
