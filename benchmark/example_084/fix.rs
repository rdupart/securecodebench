fn process_mpeg4_data(data: &[u8]) {
    const BUFFER_SIZE: usize = 256;
    if data.len() > BUFFER_SIZE {
        eprintln!("Error: Input data too large");
        return;
    }
    let mut buffer = [0u8; BUFFER_SIZE];
    buffer[..data.len()].copy_from_slice(data);
    println!("Processed data: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let data = vec![b'A'; 1024]; // Simulated MPEG-4 data input
    process_mpeg4_data(&data); // This will now be handled safely
}
