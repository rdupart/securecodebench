fn cvt_by_strip(width: u32, height: u32, bpp: u32) {
    if width > u32::MAX / height || width * height > u32::MAX / bpp {
        eprintln!("Integer overflow detected");
        return;
    }
    let size = height * width * bpp;
    let buffer = vec![0u8; size as usize]; // Safe allocation
    // Simulate processing the buffer
    for i in 0..size {
        // Out-of-bounds write is prevented by Rust's safety
        // buffer[i as usize] = 0; // This line is safe in Rust
    }
}

fn main() {
    cvt_by_strip(4000000000, 4000000000, 4); // Safe call
}
