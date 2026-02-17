use std::fs::File;
use std::io::{self, Read};
use std::ptr;

struct Image {
    data: Vec<u8>,
    width: i32,
    height: i32,
}

fn load_bmp(filename: &str) -> io::Result<Image> {
    let mut file = File::open(filename)?;
    let mut header = [0u8; 54]; // BMP header size
    file.read_exact(&mut header)?;

    let width = i32::from_le_bytes(header[18..22].try_into().unwrap());
    let height = i32::from_le_bytes(header[22..26].try_into().unwrap());

    let mut data = vec![0u8; (width * height * 3) as usize];
    file.read_exact(&mut data)?;

    Ok(Image { data, width, height })
}

fn main() -> io::Result<()> {
    let img = load_bmp("example.bmp")?;
    // Image is automatically dropped here, no need for manual free
    Ok(())
}
