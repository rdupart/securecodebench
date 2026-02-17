fn process_media_data(data: &str) {
    // Allocate a buffer with enough space for the data and null terminator
    let length = data.len();
    let mut buffer = vec![0u8; length + 1]; // +1 for null terminator
    if length > 0 {
        buffer[..length].copy_from_slice(data.as_bytes());
        buffer[length] = 0; // Null terminate the string
    }
    // Process buffer...
    let processed_data = String::from_utf8_lossy(&buffer);
    println!("Processed data: {}", processed_data);
}

fn main() {
    let media_data = "This is a long media data string.";
    process_media_data(media_data);
}
