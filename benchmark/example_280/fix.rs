use std::env;
use std::process;

fn process_data(input: u32) {
    let size: u32 = 100;
    if input > u32::MAX - size {
        eprintln!("Input too large, potential overflow detected");
        process::exit(1);
    }
    let total_size = size + input; // Safe from overflow

    let buffer = vec![b'A'; total_size as usize]; // Allocating buffer
    // Use the buffer (for demonstration, we just create it)
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <input>", args[0]);
        process::exit(1);
    }

    let input: u32 = args[1].parse().unwrap_or(0);
    process_data(input);
}
