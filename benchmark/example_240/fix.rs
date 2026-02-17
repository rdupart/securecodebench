fn process_rtf_data(rtf_data: &str) {
    let mut buffer = [0u8; 256]; // Fixed-size buffer
    let data_bytes = rtf_data.as_bytes();
    let len = std::cmp::min(data_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&data_bytes[..len]);
    buffer[len] = 0; // Ensure null termination
    println!("Processed RTF Data: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let rtf_data = std::env::args().nth(1).expect("Usage: <program> <rtf_data>");
    process_rtf_data(&rtf_data);
}
