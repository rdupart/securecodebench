use std::fs::File;
use std::io::{self, Read, Seek, SeekFrom};

fn process_dir_file(filename: &str) -> io::Result<()> {
    let mut file = File::open(filename)?;
    
    let mut offset_bytes = [0u8; 4];
    file.read_exact(&mut offset_bytes)?;
    let offset = u32::from_le_bytes(offset_bytes);

    // Fixed: Validate the offset before using it
    if offset < 1024 {
        let mut buffer = vec![0u8; 2048];
        file.seek(SeekFrom::Start(offset.into()))?;
        file.read_exact(&mut buffer)?;
    } else {
        eprintln!("Invalid offset: {}", offset);
    }
    
    Ok(())
}

fn main() {
    if let Err(e) = process_dir_file("malicious.dir") {
        eprintln!("Error: {}", e);
    }
}
