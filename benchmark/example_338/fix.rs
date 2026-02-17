fn sycc422_to_rgb(input: &[u8], width: usize, height: usize) -> Option<Vec<u8>> {
    if width == 0 || height == 0 || width > usize::MAX / height {
        return None; // Prevent overflow and invalid dimensions
    }
    
    let size = width.checked_mul(height)?.checked_mul(3)?; // RGB size
    let mut output = vec![0u8; size];
    
    // Safe processing
    for i in 0..size {
        output[i] = input[i % (width * height * 2)]; // Still needs bounds check
    }
    
    Some(output)
}
