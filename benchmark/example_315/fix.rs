fn process_data(length: usize, data: &str) {
    // Check for potential overflow
    if length > usize::MAX / std::mem::size_of::<u8>() {
        eprintln!("Invalid length: overflow detected");
        return;
    }

    let buffer_size = length;
    let mut buffer = Vec::with_capacity(buffer_size);
    
    // Copy data into buffer safely
    buffer.extend_from_slice(data.as_bytes());
    buffer.truncate(length); // Ensure we do not exceed the length
    buffer.push(0); // Null-terminate the string

    println!("Processed data: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let input_data = "Example data";
    let length = 100; // Safe length
    process_data(length, input_data);
}
