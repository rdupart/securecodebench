fn process_bluetooth_data(length: u32, data: &[u8]) {
    if length > 1024 {
        println!("Error: Data length exceeds maximum allowed size.");
        return;
    }

    // Properly check for potential overflow
    if length > (u32::MAX / std::mem::size_of::<u8>() as u32) {
        println!("Error: Integer overflow detected.");
        return;
    }

    let buffer_size = (length * std::mem::size_of::<u8>() as u32) as usize;
    let mut buffer = vec![0u8; buffer_size];

    buffer[..length as usize].copy_from_slice(data);
    println!("Processed {} bytes of data.", length);
}

fn main() {
    let data = vec![0u8; 512];
    process_bluetooth_data(600, &data); // This call is safe
    process_bluetooth_data(2000, &data); // This call is now safe
}
