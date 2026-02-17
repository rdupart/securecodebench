use std::io::{self, Write};

fn process_dmp(input: &str) {
    const BUFFER_SIZE: usize = 256;

    // Fixed: validate input length
    if input.len() >= BUFFER_SIZE {
        eprintln!("Input too long");
        return;
    }

    let mut buffer = String::new();
    write!(buffer, "Processing DMP: {}\n", input).unwrap();
    print!("{}", buffer);
}

fn main() {
    // Simulating a long input that could cause a crash
    let long_input = "A".repeat(299); // Create a long string

    process_dmp(&long_input);
}
