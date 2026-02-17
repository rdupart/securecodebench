fn get_exif_property(component_count: u32) {
    // Check for potential overflow before allocation
    if component_count > u32::MAX / std::mem::size_of::<u32>() as u32 {
        eprintln!("Component count too large");
        return;
    }

    let size = (component_count as usize) * std::mem::size_of::<u32>();
    let mut components: Vec<u32> = Vec::with_capacity(size / std::mem::size_of::<u32>());

    // Simulate processing the components
    for i in 0..component_count {
        components.push(i); // Safe access
    }
}

fn main() {
    // Example of a large component count that could cause overflow
    get_exif_property(u32::MAX); // This will now be handled safely
}
