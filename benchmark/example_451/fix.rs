fn png_set_PLTE(palette: &[u8], bit_depth: u8) {
    if bit_depth < 1 || bit_depth > 8 {
        eprintln!("Invalid bit depth: {}", bit_depth);
        return;
    }

    // Safe allocation based on the actual size of the palette
    let max_palette_length = 256;
    let mut plte = vec![0u8; max_palette_length * 4];

    // Ensure we copy only the allowed number of bytes
    let copy_size = std::cmp::min(plte.len(), palette.len());
    plte[..copy_size].copy_from_slice(&palette[..copy_size]);

    // Further processing...
}

fn main() {
    let palette: Vec<u8> = vec![0; 300]; // Example palette larger than expected
    png_set_PLTE(&palette, 8);
}
