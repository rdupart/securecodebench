use std::fs::File;
use std::io::{self, Read};
use std::mem;

fn process_file(filename: &str) -> io::Result<()> {
    let mut file = File::open(filename)?;
    
    let mut data_size_bytes = [0u8; mem::size_of::<u32>()];
    file.read_exact(&mut data_size_bytes)?;
    let data_size = u32::from_le_bytes(data_size_bytes);

    // Validate size to prevent buffer overflow
    if data_size > 1024 * 1024 { // Limit to 1MB
        return Err(io::Error::new(io::ErrorKind::InvalidData, "Data size too large"));
    }

    let mut buffer = vec![0u8; data_size as usize];
    file.read_exact(&mut buffer)?;
    
    println!("Data read: {:?}", String::from_utf8_lossy(&buffer));
    Ok(())
}

fn main() -> io::Result<()> {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <filename>", args[0]);
        return Ok(());
    }
    process_file(&args[1])?;
    Ok(())
}
