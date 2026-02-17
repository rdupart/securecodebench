fn process_mpeg4_data(data: &[u8]) {
    if data.len() < 8 {
        return; // Not enough data
    }

    let buffer_size = (data[0] as usize) + (data[1] as usize);
    let buffer_size = if buffer_size > 1024 { 1024 } else { buffer_size }; // Limit size

    let mut buffer = vec![0u8; buffer_size]; // Initialize buffer

    let data_length = data.len() - 2; // Adjust for header
    let length_to_copy = if data_length > buffer_size { buffer_size } else { data_length };

    for i in 0..length_to_copy {
        buffer[i] = data[i + 2];
    }

    println!("Processed {} bytes of MPEG-4 data.", buffer_size);
}

fn main() {
    let mpeg4_data: [u8; 5] = [0x05, 0x03, 0x01, 0x02, 0x03]; // Example data
    process_mpeg4_data(&mpeg4_data);
}
