fn process_font_data(font_data: &[u8]) {
    let mut buffer = [0u8; 256]; // Fixed size buffer
    let data_size = font_data.len().min(buffer.len());
    buffer[..data_size].copy_from_slice(&font_data[..data_size]);
    // Ensure null termination
    if data_size < buffer.len() {
        buffer[data_size] = 0; // Null-terminate
    }
    // Further processing...
    println!("Processed font data: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let crafted_data = vec![b'A'; 512]; // Larger than buffer
    process_font_data(&crafted_data); // Safe call
}
