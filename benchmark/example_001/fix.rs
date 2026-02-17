fn fixed_function(input: &str) {
    let mut buffer = [0u8; 100];
    // Safely copy input to buffer, ensuring we do not overflow
    let bytes = input.as_bytes();
    let len = bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = 0; // Null-terminate
    println!("Buffer content: {:?}", std::str::from_utf8(&buffer).unwrap());
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() > 1 {
        fixed_function(&args[1]);
    } else {
        println!("Usage: <input>");
    }
}
