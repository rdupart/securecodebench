use std::io::{self, Write};

fn fixed_function(input: &str) {
    let buffer_size = 64;
    let mut buffer = String::with_capacity(buffer_size);
    // Use `input` up to `buffer_size - 1` to prevent overflow
    buffer.push_str(&input[..input.len().min(buffer_size - 1)]);
    println!("Buffer content: {}", buffer);
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <input_string>", args[0]);
        std::process::exit(1);
    }
    fixed_function(&args[1]);
}
