use std::io::{self, Write};

fn safe_function(input: &str) {
    let buffer_size = 64;
    // Proper bounds checking to prevent buffer overflow
    if input.len() >= buffer_size {
        eprintln!("Input too long!");
        std::process::exit(1);
    }
    let mut buffer = [0u8; 64];
    buffer[..input.len()].copy_from_slice(input.as_bytes());
    println!("Buffer content: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        println!("Usage: {} <input>", args[0]);
        return;
    }
    safe_function(&args[1]);
}
