fn fixed_function(size: usize) {
    // Allocate a buffer with size + 1 for null terminator
    let mut buffer = vec![0u8; size + 1];

    // Fill the buffer correctly
    for i in 0..size {
        buffer[i] = b'A';
    }
    buffer[size] = 0; // Null-terminate the string

    // Print the buffer as a string
    println!("Buffer content: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    fixed_function(10);
}
