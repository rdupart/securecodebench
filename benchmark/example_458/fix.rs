use std::env;

fn handle_request(request: &str) {
    let mut buffer = [0u8; 256]; // Create a buffer of 256 bytes

    // Copy the request safely, ensuring it fits in the buffer
    let bytes_to_copy = request.len().min(buffer.len() - 1);
    buffer[..bytes_to_copy].copy_from_slice(&request.as_bytes()[..bytes_to_copy]);
    buffer[bytes_to_copy] = 0; // Null terminate the buffer

    println!("Handled request: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <request>", args[0]);
        std::process::exit(1);
    }

    handle_request(&args[1]);
}
