fn process_meta_action(data: &[u8]) {
    let mut buffer = [0u8; 256];

    // Fixed code: bounds checking before copying
    if data.len() > 0 && data.len() < buffer.len() {
        buffer[..data.len()].copy_from_slice(data);
        // Ensure null-termination
        buffer[data.len()] = 0;
    } else {
        eprintln!("Error: data length exceeds buffer size");
        return;
    }

    // Process the buffer (not shown)
    println!("Processed: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    // Simulating reading from a crafted file
    let crafted_data = vec![b'A'; 299]; // 299 'A's
    process_meta_action(&crafted_data); // Length exceeds buffer size
}
