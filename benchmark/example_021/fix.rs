fn cairo_truetype_index_to_ucs4(font_data: &[u8]) {
    let mut ucs4 = [0u32; 256]; // Safe size allocation

    // Preventing buffer overflow by limiting the loop
    for (i, &byte) in font_data.iter().enumerate().take(256) {
        ucs4[i] = byte as u32;
    }
}

fn main() {
    let font_data: Vec<u8> = vec![b'A'; 300]; // Sample font data
    cairo_truetype_index_to_ucs4(&font_data); // Call with oversized length
}
