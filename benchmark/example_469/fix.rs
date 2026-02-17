use std::fs::File;
use std::io::{self, Read};

fn process_file(filename: &str) -> io::Result<()> {
    let mut file = File::open(filename)?;
    
    let mut data_size_bytes = [0u8; 4];
    file.read_exact(&mut data_size_bytes)?;

    let data_size = u32::from_le_bytes(data_size_bytes);

    // Fix: Add a maximum size limit to prevent buffer overflow
    if data_size > 1024 * 1024 {
        eprintln!("Data size too large: {}", data_size);
        return Err(io::Error::new(io::ErrorKind::InvalidData, "Data size too large"));
    }

    let mut buffer = vec![0u8; data_size as usize];
    file.read_exact(&mut buffer)?;

    // Process buffer...

    Ok(())
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <filename>", args[0]);
        return;
    }
    if let Err(e) = process_file(&args[1]) {
        eprintln!("Error processing file: {}", e);
    }
}
