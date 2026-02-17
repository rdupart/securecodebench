use std::io::{self, Write};

fn fixed_function(input: &str) {
    let buffer_size = 256;
    if input.len() >= buffer_size {
        eprintln!("Input too long!");
        return;
    }
    let mut buffer = [0u8; 256];
    buffer[..input.len()].copy_from_slice(input.as_bytes());
    println!("Buffer content: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <input>", args[0]);
        return;
    }
    fixed_function(&args[1]);
}
