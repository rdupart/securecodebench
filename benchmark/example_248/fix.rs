struct Data {
    value: i32,
}

fn fixed_example() {
    let data = Box::new(Data { value: 42 });

    // Simulating use of data
    println!("Value before free: {}", data.value);

    // Properly handling memory before dropping
    let value = data.value; // Store the value
    drop(data); // Explicitly drop the Box

    // Use the stored value instead of accessing freed memory
    println!("Value after free: {}", value); // Safe access
}

fn main() {
    fixed_example();
}
