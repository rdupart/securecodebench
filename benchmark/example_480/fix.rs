fn load_resources(image_entry_size: u32) {
    if image_entry_size == 0 {
        eprintln!("Invalid image entry size");
        return;
    }

    let size = image_entry_size.checked_sub(1);
    match size {
        Some(size) if size > u32::MAX => {
            eprintln!("Size underflow detected");
            return;
        },
        Some(size) => {
            let buffer = vec![0u8; size as usize]; // Safe allocation
            // Use buffer safely
            // No out-of-bounds access
        },
        None => {
            eprintln!("Size underflow detected");
        }
    }
}

fn main() {
    load_resources(1); // Safe call
}
