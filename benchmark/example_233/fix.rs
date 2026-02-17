fn process_array(count: usize) {
    const MAX_ARRAY_SIZE: usize = 10;
    let mut array = [0; MAX_ARRAY_SIZE];

    // Fix: Validate count to prevent out-of-bounds access
    if count > MAX_ARRAY_SIZE {
        println!("Invalid count: {}. Must be between 0 and {}.", count, MAX_ARRAY_SIZE);
        return;
    }

    for i in 0..count {
        array[i] = i as i32;
    }
}

fn main() {
    let count: usize = std::env::args()
        .nth(1)
        .expect("Usage: <count>")
        .parse()
        .expect("Invalid number");
    process_array(count);
}
