fn add_pseudoheader(buffer: &mut [u8], data_length: usize) {
    if data_length > buffer.len() {
        // Prevent integer underflow by checking if data_length is valid
        eprintln!("Data length exceeds buffer size.");
        return;
    }
    let remaining_space = buffer.len() - data_length;
    buffer[remaining_space..].fill(0); // Safe operation
}

fn main() {
    let mut buffer = [0u8; 10];
    let data_length = 15; // This will trigger the error message
    add_pseudoheader(&mut buffer, data_length);
}
