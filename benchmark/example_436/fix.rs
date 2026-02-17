use std::io::{self, Write};

fn set_prompt(input: &str) {
    // Properly handle user input to avoid format string vulnerability
    println!("{}", input);  // Safe output
}

fn main() {
    let mut user_input = String::new();
    print!("Enter your prompt: ");
    io::stdout().flush().unwrap();  // Ensure prompt is shown before input
    io::stdin().read_line(&mut user_input).unwrap();
    let user_input = user_input.trim();  // Remove newline character
    set_prompt(user_input);
}
