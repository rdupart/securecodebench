use std::env;
use std::ffi::CString;
use std::ptr;

fn process_file(filename: &str, size: usize) {
    let actual_size = if size < 10 {
        10 // Default minimum size
    } else {
        size - 10 // Safe since size >= 10
    };

    let buffer = vec![0u8; actual_size]; // Allocate buffer safely
    println!("Buffer allocated with size: {}", actual_size);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 3 {
        eprintln!("Usage: {} <filename> <size>", args[0]);
        std::process::exit(1);
    }

    let size: usize = args[2].parse().unwrap_or(0);
    process_file(&args[1], size);
}
