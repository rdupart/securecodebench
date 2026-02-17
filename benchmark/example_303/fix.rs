use std::fs::File;
use std::io::{self, Read};
use std::path::Path;

fn process_recording_file<P: AsRef<Path>>(filename: P) -> io::Result<()> {
    let mut file = File::open(filename)?;
    let metadata = file.metadata()?;
    let filesize = metadata.len();

    // Fixed: Check for potential overflow
    if filesize > std::u32::MAX as u64 {
        return Err(io::Error::new(io::ErrorKind::InvalidData, "File size too large"));
    }

    let buffer_size = (filesize + 1) as usize;
    let mut buffer = vec![0u8; buffer_size];

    file.read_exact(&mut buffer[..filesize as usize])?;
    // Process the buffer...
    println!("Processing file of size {} bytes", filesize);

    Ok(())
}

fn main() {
    let filename = std::env::args().nth(1).expect("Usage: <filename>");
    if let Err(e) = process_recording_file(&filename) {
        eprintln!("Error: {}", e);
    }
}
