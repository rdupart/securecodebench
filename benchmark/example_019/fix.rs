fn safe_function(input: &str) {
    let mut buffer = [0u8; 64];
    // Proper bounds checking
    let len = input.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&input.as_bytes()[..len]);
    buffer[len] = 0; // Null-terminate
    println!("Buffer content: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <input_string>", args[0]);
        std::process::exit(1);
    }
    safe_function(&args[1]);
}
