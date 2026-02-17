use std::io::{self, Write};

fn execute_command(cmd: &str) {
    // Safe output using format string
    println!("{}", cmd);
}

fn main() {
    let mut user_input = String::new();
    print!("Enter command: ");
    io::stdout().flush().unwrap();
    io::stdin().read_line(&mut user_input).unwrap();
    // Remove newline character
    let user_input = user_input.trim();
    execute_command(user_input);
}
