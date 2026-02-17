fn process_data(size: i32) {
    // Check for underflow
    if size <= 0 {
        eprintln!("Invalid size: {}", size);
        return;
    }

    let buffer_size = (size - 1) as usize; // Safe as size is guaranteed to be > 0
    let mut buffer = vec![0u8; buffer_size + 1]; // +1 for null terminator

    buffer[..buffer_size].fill(b'A'); // Safe copy
    buffer[buffer_size] = 0; // Null-terminate the string

    println!("Processed data: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    process_data(1); // Safe call
}
