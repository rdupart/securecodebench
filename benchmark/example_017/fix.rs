fn fixed_function(input: &str) {
    let mut buffer = [0u8; 256];
    let ptr = "Initialized pointer"; // Initialize pointer

    // Copy input safely
    let bytes = input.as_bytes();
    let len = bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = 0; // Null-terminate

    println!("Pointer value: {}", ptr);
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <input>", args[0]);
        std::process::exit(1);
    }
    fixed_function(&args[1]);
}
