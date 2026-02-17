fn process_array_buffer(length: usize) {
    if length == 0 {
        // Fix: Handle zero-length case gracefully
        println!("Error: Length must be greater than zero.");
        return;
    }
    let buffer = vec![0u8; length]; // Safe allocation
    buffer[0] = b'A'; // Safe access
    println!("Buffer first element: {}", buffer[0] as char);
}

fn main() {
    process_array_buffer(0); // No longer triggers vulnerability
}
