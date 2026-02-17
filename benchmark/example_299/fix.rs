fn process_boot_image(image_size: u32) {
    if image_size <= 0x100 {
        eprintln!("Invalid image size");
        return; // Prevent underflow
    }
    let buffer_size = image_size - 0x100;
    let buffer = vec![0u8; buffer_size as usize]; // Safe allocation
    // Process the boot image...
}

fn main() {
    let image_size: u32 = 0x100; // This will now be handled safely
    process_boot_image(image_size);
}
