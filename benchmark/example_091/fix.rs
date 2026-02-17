fn process_selection(size: usize) {
    if size == 0 {
        println!("Invalid size");
        return;
    }

    // Simulating a selection attribute in a XUL tree element
    let selection = vec![0u8; size];

    // Prevent integer overflow
    let large_value: usize = 1_000_000;
    if size > usize::MAX - large_value {
        println!("Size too large, potential overflow");
        return;
    }
    let total_size = size + large_value;

    // Allocate memory based on validated size
    let buffer = vec![0u8; total_size];

    // Use the buffer (omitted for brevity)
}

fn main() {
    process_selection(usize::MAX); // Large size to test fix
}
