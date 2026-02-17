use std::fs::File;
use std::io::{self, Read};

fn zip_encode(input: &[u8]) {
    let mut buffer = [0u8; 256];
    for i in 0..input.len().min(buffer.len()) { // Safe bounds checking
        buffer[i] = input[i];
    }
}

fn main() -> io::Result<()> {
    let filename = std::env::args().nth(1).expect("Usage: <input_file>");
    let mut file = File::open(filename)?;
    let mut data = Vec::new();
    file.read_to_end(&mut data)?;

    zip_encode(&data);
    Ok(())
}
