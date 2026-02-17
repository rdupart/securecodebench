fn process_image_data(data: &[u8]) {
    const IMAGE_DATA_SIZE: usize = 1024;
    
    // Fixed: check if size exceeds buffer size
    if data.len() > IMAGE_DATA_SIZE {
        eprintln!("Error: Image data size exceeds buffer limit");
        return;
    }
    
    let mut buffer = [0u8; IMAGE_DATA_SIZE];
    buffer[..data.len()].copy_from_slice(data);
    println!("Processed image data: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    // Simulated crafted image data
    let crafted_data = vec![b'A'; 2048]; // Larger than buffer

    process_image_data(&crafted_data); // Trigger vulnerability
}
