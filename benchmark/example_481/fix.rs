fn process_data(size: u32) {
    // Check for underflow and ensure size is within bounds
    if size == 0 || size > u32::MAX - 1 {
        eprintln!("Invalid size");
        return;
    }

    let buffer_size = size - 1;
    let mut buffer = ['\0' as char; 10];

    // Prevent out-of-bounds write
    if buffer_size as usize >= buffer.len() {
        eprintln!("Buffer size exceeds limit");
        return;
    }

    for i in 0..=buffer_size {
        buffer[i as usize] = 'A';
    }
    println!("Processed data: {:?}", buffer);
}

fn main() {
    process_data(0); // Safe now
}
