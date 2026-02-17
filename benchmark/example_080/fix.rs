fn process_mpeg4_data(data: &[u8]) {
    let buffer_size = 256;
    if data.len() >= buffer_size {
        println!("Data length is too large");
        return;
    }
    let mut buffer = vec![0u8; buffer_size];
    buffer[..data.len()].copy_from_slice(data); // Safe copy
    println!("Processed data: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let data = vec![b'A'; 1024]; // Fill with 'A's
    process_mpeg4_data(&data[..256]); // Safe call
}
