fn process_font_data(data: &[u8]) {
    const MIN_HEADER_SIZE: usize = 8;

    if data.len() < MIN_HEADER_SIZE {
        println!("Data length is too small.");
        return;
    }

    let segment_header_size = data[0] as usize; // Assume first byte indicates size

    // Check for potential integer overflow
    if segment_header_size > usize::MAX - MIN_HEADER_SIZE {
        println!("Invalid segment header size.");
        return;
    }

    let total_size = segment_header_size + MIN_HEADER_SIZE;

    let buffer = vec![0u8; total_size]; // Safe allocation
    buffer.copy_from_slice(&data[..total_size]); // Safe copy
    println!("Processed font data successfully.");
}

fn main() {
    let data: [u8; 10] = [0xFF; 10]; // Simulate received data
    process_font_data(&data);
}
