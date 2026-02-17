use std::env;
use std::process;

fn process_data(size: usize) {
    // Check for potential overflow
    if size == 0 || size > usize::MAX / std::mem::size_of::<i32>() {
        eprintln!("Invalid size: {}", size);
        process::exit(1);
    }

    let mut buffer: Vec<i32> = vec![0; size];

    // Simulate processing data
    for i in 0..size {
        buffer[i] = i as i32;
    }

    // Output the data
    for &value in &buffer {
        print!("{} ", value);
    }
    println!();
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <size>", args[0]);
        process::exit(1);
    }

    let size: usize = args[1].parse().unwrap_or(0);
    process_data(size);
}
