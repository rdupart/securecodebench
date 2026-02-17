fn process_excel_data(input: &str) {
    let mut buffer = [0u8; 100]; // Fixed size buffer
    let bytes = input.as_bytes();
    let len = bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = 0; // Ensure null-termination
    println!("Processed data: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        println!("Usage: {} <excel_data>", args[0]);
        return;
    }
    process_excel_data(&args[1]);
}
