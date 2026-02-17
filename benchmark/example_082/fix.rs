fn process_mpeg4_data(data: &[u8]) {
    let buffer_size = 256;
    if data.len() > buffer_size {
        eprintln!("Error: Data length exceeds buffer size.");
        return;
    }

    let mut buffer = vec![0u8; buffer_size];
    buffer[..data.len()].copy_from_slice(data);
    
    // Use the buffer as a string
    let processed_data = String::from_utf8_lossy(&buffer);
    println!("Processed data: {}", processed_data);
}

fn main() {
    let crafted_data = vec![b'A'; 512]; // Simulating crafted MPEG-4 data

    // Call the fixed function
    process_mpeg4_data(&crafted_data); // Now safe
}
