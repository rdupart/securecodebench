fn process_data(data: u32) {
    let mut result: u32 = 10; // Initial value
    if data > result {
        println!("Error: Underflow would occur.");
        return; // Prevent underflow
    }
    result -= data;
    println!("Result: {}", result);
}

fn main() {
    let input: u32 = 15; // This will trigger the error message
    process_data(input);
}
