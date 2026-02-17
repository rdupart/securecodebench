use std::io::{self, Write};

fn touch_controller_function(input: &str) {
    const BUFFER_SIZE: usize = 64;

    if input.len() >= BUFFER_SIZE {
        eprintln!("Input too long!");
        return;
    }

    let mut buffer = [0u8; BUFFER_SIZE];
    buffer[..input.len()].copy_from_slice(input.as_bytes());
    println!("Buffer content: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() > 1 {
        touch_controller_function(&args[1]);
    } else {
        println!("Usage: {} <input>", args[0]);
    }
}
