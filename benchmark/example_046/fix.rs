use std::fs::File;
use std::io::{self, Read};

fn lzw_encode(input: &[u8]) {
    let mut output = Vec::with_capacity(input.len() * 2); // Allocate output buffer

    for &byte in input {
        // Ensure we do not write beyond the allocated output buffer
        if output.len() < input.len() * 2 {
            output.push(byte);
        }
    }
}

fn main() -> io::Result<()> {
    let filename = std::env::args().nth(1).expect("Usage: <input_file>");
    let mut file = File::open(&filename)?;
    let mut buffer = Vec::new();
    file.read_to_end(&mut buffer)?;

    lzw_encode(&buffer);
    Ok(())
}
