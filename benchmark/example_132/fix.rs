use std::fs::File;
use std::io::{self, Read};

fn process_image(filename: &str) -> io::Result<()> {
    let mut file = File::open(filename)?;
    let size = 1024;
    let mut buffer = vec![0; size];

    // Simulate reading image data
    file.read_exact(&mut buffer)?;

    // Properly handle resizing
    let new_size = size / 2;
    let mut new_buffer = Vec::with_capacity(new_size);
    new_buffer.extend_from_slice(&buffer[..new_size]);

    // Use new_buffer safely here...

    Ok(())
}

fn main() {
    if let Err(e) = process_image("example.jpg") {
        eprintln!("Error processing image: {}", e);
    }
}
