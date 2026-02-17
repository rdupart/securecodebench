use std::env;
use std::num::NonZeroU32;

fn process_dir_file(size: NonZeroU32) {
    let size_kb = size.get();
    // Check for potential overflow before allocation
    let buffer_size = size_kb.checked_mul(1024).expect("Size too large to allocate");

    let buffer = vec![0u8; buffer_size as usize]; // Allocate and initialize buffer

    // Simulated processing of the buffer
    for byte in buffer.iter() {
        // Process each byte (simulated)
        let _ = byte; // Just to avoid unused variable warning
    }
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <size>", args[0]);
        return;
    }

    let size: u32 = args[1].parse().expect("Invalid size");
    if size == 0 {
        eprintln!("Size must be greater than 0");
        return;
    }

    process_dir_file(NonZeroU32::new(size).unwrap());
}
