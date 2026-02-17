fn process_asset_entries(data: &[u8]) {
    let buffer_size = 256;

    // Check for length before copying
    if data.len() >= buffer_size {
        println!("Error: Data length exceeds buffer size.");
        return;
    }

    let mut buffer = vec![0u8; buffer_size];
    buffer[..data.len()].copy_from_slice(data);
    println!("Processed data: {}", String::from_utf8_lossy(&buffer[..data.len()]));
}

fn main() {
    let crafted_data = vec![b'A'; 300]; // 300 bytes, larger than buffer
    process_asset_entries(&crafted_data); // Call with oversized data
}
