fn process_image(resolution_unit: i32) {
    let width: i32 = 1000;
    let height: i32 = 1000;

    // Check for potential overflow before performing multiplication
    if resolution_unit > 0 && width > i32::MAX / height / resolution_unit {
        println!("Integer overflow detected!");
        std::process::exit(1);
    }

    let area = width * height * resolution_unit;

    // Simulate further processing...
    println!("Image area: {}", area);
}

fn main() {
    let crafted_offset: i32 = i32::MAX; // This could lead to overflow
    process_image(crafted_offset);
}
