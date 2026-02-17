fn process_iwork_file(file_content: &str) {
    let mut buffer = [0u8; 256]; // Fixed-size buffer
    let bytes = file_content.as_bytes();
    let len = std::cmp::min(bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = 0; // Null-terminate the buffer
    println!("Processed content: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <iWork file content>", args[0]);
        std::process::exit(1);
    }
    process_iwork_file(&args[1]);
}
