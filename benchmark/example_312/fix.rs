fn process_input(input_length: u32, input_data: &[u8]) {
    if input_length < 4 {
        println!("Input length too small");
        return; // Prevent underflow
    }
    let buffer_size = input_length - 4;
    let buffer: Vec<u8> = input_data.iter().take(buffer_size as usize).cloned().collect();
    println!("Processed data: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let data = b"example";
    process_input(2, data); // This will now be handled safely
}
