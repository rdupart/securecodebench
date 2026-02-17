fn opj_tcd_get_decoded_tile_size(width: u32, height: u32) -> Result<u32, &'static str> {
    if width > u32::MAX / height / 4 {
        return Err("Integer overflow detected");
    }
    let tile_size = width * height * 4; // Assuming 4 bytes per pixel
    Ok(tile_size)
}

fn main() {
    let width: u32 = std::u32::MAX; // Simulating a large width
    let height: u32 = 2; // Small height
    match opj_tcd_get_decoded_tile_size(width, height) {
        Ok(size) => println!("Decoded tile size: {}", size),
        Err(e) => eprintln!("{}", e),
    }
}
