fn process_layout(width: i32, height: i32) {
    // Check for overflow before performing the multiplication
    if width > 0 && height > 0 && width > i32::MAX / height {
        println!("Error: Integer overflow detected.");
        return;
    }
    let area = width * height;
    println!("Area: {}", area);
}

fn main() {
    let width = 2_000_000_000; // Large value
    let height = 2_000_000_000; // Large value
    process_layout(width, height); // Safe now
}
