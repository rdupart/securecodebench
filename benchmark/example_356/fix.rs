fn idna_to_ascii_4i(input: &str) {
    const MAX_INPUT_LENGTH: usize = 64;
    let mut buffer = [0u8; 32]; // Fixed size buffer

    if input.len() >= MAX_INPUT_LENGTH {
        println!("Input too long");
        return;
    }
    // Safe copy with bounds checking
    let bytes = input.as_bytes();
    let len = bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = 0; // Ensure null termination
    println!("Processed input: {:?}", std::str::from_utf8(&buffer).unwrap());
}

fn main() {
    let input = std::env::args().nth(1).unwrap_or_default();
    idna_to_ascii_4i(&input);
}
