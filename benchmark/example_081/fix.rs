fn process_mpeg4_data(data: &[u8]) {
    let buffer_size = 256;
    
    // Properly check length to prevent buffer overflow
    if data.len() >= buffer_size {
        eprintln!("Error: Data length exceeds buffer size.");
        return; // Prevent overflow
    }

    let mut buffer = vec![0u8; buffer_size];
    buffer[..data.len()].copy_from_slice(data);
    buffer[data.len()] = 0; // Null-terminate the string

    println!("Processed data: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    // Simulating crafted MPEG-4 data
    let crafted_data = vec![b'A'; 300]; // 300 bytes of 'A'

    process_mpeg4_data(&crafted_data); // This will now be safely handled
}
