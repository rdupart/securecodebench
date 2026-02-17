use std::fs::File;
use std::io::{self, Read};

fn process_file_attachment(filename: &str) -> io::Result<()> {
    let mut file = File::open(filename)?;
    let mut buffer = [0u8; 256]; // Safe buffer size

    // Read file contents into buffer with proper bounds checking
    let bytes_read = file.read(&mut buffer)?;
    let contents = String::from_utf8_lossy(&buffer[..bytes_read]);

    // Process the file (e.g., print its contents)
    println!("File contents: {}", contents);

    Ok(())
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <filename>", args[0]);
        std::process::exit(1);
    }
    if let Err(e) = process_file_attachment(&args[1]) {
        eprintln!("Error: {}", e);
    }
}
