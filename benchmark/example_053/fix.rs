use std::fs::File;
use std::io::{self, Read};

fn process_dir_file(filename: &str) -> io::Result<()> {
    let mut file = File::open(filename)?;
    
    let mut header = [0u8; 8];
    file.read_exact(&mut header)?;

    let data_size = u32::from_le_bytes(header[4..8].try_into().unwrap());

    // Check for size limits to prevent buffer overflow
    if data_size > 1024 * 1024 {
        eprintln!("Data size too large: {}", data_size);
        return Ok(());
    }

    let mut buffer = vec![0u8; data_size as usize];
    file.read_exact(&mut buffer)?;

    println!("Processing {} with size {}", filename, data_size);
    Ok(())
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <dir_file>", args[0]);
        return;
    }
    if let Err(e) = process_dir_file(&args[1]) {
        eprintln!("Error: {}", e);
    }
}
