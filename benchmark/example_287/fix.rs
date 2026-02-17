fn process_data(size: u32) {
    if size == 0 {
        println!("Invalid size");
        return; // Prevent underflow
    }

    let buffer_size = size - 1;
    let buffer = vec![0; buffer_size as usize]; // Allocate buffer safely

    // Simulate data processing
    for i in 0..buffer_size {
        buffer[i as usize] = 'A' as u8; // Fill buffer with 'A'
    }

    println!("Processed {} bytes", buffer_size);
}

fn main() {
    let size: u32 = 0; // This will not cause an underflow anymore
    process_data(size);
}
