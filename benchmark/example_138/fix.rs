use std::env;
use std::process;

fn process_data(size: usize) {
    // Check for potential overflow before allocation
    if size > std::usize::MAX / std::mem::size_of::<u32>() {
        eprintln!("Size too large for allocation");
        return;
    }

    let mut buffer: Vec<u32> = vec![0; size];
    
    // Simulate processing data
    for i in 0..size {
        buffer[i] = i as u32;
    }
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <size>", args[0]);
        process::exit(1);
    }

    let size: usize = args[1].parse().unwrap_or(0);
    process_data(size);
}
