use std::env;
use std::io;

fn process_data(data: i32) -> Result<(), io::Error> {
    // Fixed code: check for potential integer overflow
    if data < 0 || data > i32::MAX / 4 {
        return Err(io::Error::new(io::ErrorKind::InvalidInput, "Input data is too large, potential overflow."));
    }

    let size = (data * 4) as usize;
    let mut buffer = vec![0u8; size]; // Allocate buffer

    // Simulate processing
    for i in 0..size {
        buffer[i] = b'A'; // Write to buffer
    }

    println!("Processed data of size: {}", size);
    Ok(())
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <data>", args[0]);
        std::process::exit(1);
    }

    let data: i32 = args[1].parse().expect("Invalid number");
    if let Err(e) = process_data(data) {
        eprintln!("{}", e);
        std::process::exit(1);
    }
}
