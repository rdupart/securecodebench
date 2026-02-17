use std::io::{self, Write};

fn handler_ipcom_shell_pwd(current_dir: &str) {
    // Safe printing in Rust
    println!("Current directory: {}", current_dir);
}

fn main() {
    let mut user_input = String::new();
    print!("Enter current directory: ");
    io::stdout().flush().unwrap();
    io::stdin().read_line(&mut user_input).unwrap();
    
    // Trim newline character
    let user_input = user_input.trim();

    // Validate input to ensure it does not contain format specifiers
    if user_input.contains('%') {
        println!("Invalid input detected.");
        return;
    }

    handler_ipcom_shell_pwd(user_input);
}
