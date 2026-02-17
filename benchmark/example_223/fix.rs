use std::io::{self, Write};

fn process_audio_effects(input: &str) {
    const BUFFER_SIZE: usize = 256;
    if input.len() >= BUFFER_SIZE {
        eprintln!("Input too long!");
        return;
    }
    let mut buffer = [0u8; BUFFER_SIZE];
    buffer[..input.len()].copy_from_slice(input.as_bytes());
    println!("Processed audio effects: {}", String::from_utf8_lossy(&buffer[..input.len()]));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <input>", args[0]);
        return;
    }
    process_audio_effects(&args[1]);
}
