fn display_message(message: &str) {
    // Safe usage of format string in Rust
    println!("{}", message); // Correct usage of println!
}

fn main() {
    let input = "User input: %s"; // Simulating user input
    display_message(input);
}
