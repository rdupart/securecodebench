fn process_png_data(data: &[u8]) {
    // Properly check the length before proceeding
    if data.len() > 100 {
        eprintln!("Data length exceeds maximum allowed size");
        return;
    }

    let buffer = vec![0u8; data.len()]; // Allocate a buffer of the correct size
    buffer.copy_from_slice(data);
    println!("Processed PNG data: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    // Simulated crafted PNG data
    let crafted_data: &[u8] = b"This is a crafted PNG data.";
    process_png_data(crafted_data); // No overflow
}
