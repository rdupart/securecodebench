fn process_data(user_input: u32) {
    let buffer_size: u32 = 100; // Fixed buffer size

    // Fixed code: Check for underflow
    if user_input > buffer_size {
        println!("Data length exceeds buffer size");
        return;
    }

    let mut buffer: Vec<u32> = vec![0; buffer_size as usize];

    // Simulate processing data
    for i in 0..user_input {
        buffer[i as usize] = i; // Safe now, as user_input is validated
    }
}

fn main() {
    process_data(150); // Example input that exceeds buffer size
}
