use std::io::{self, Write};

fn fixed_function(input: &str) {
    let buffer = format!("{}", input); // Safe formatting
    print!("{}", buffer); // Safe output
}

fn main() {
    let user_input = "Hello, World!"; // Simulated user input
    fixed_function(user_input);
}
