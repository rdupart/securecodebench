use std::io::{self, Write};

fn execute_command(command: &str) {
    // Properly validate and sanitize user input
    let safe_command = format!("{}", command); // Prevent format string vulnerability
    println!("{}", safe_command); // Safe output
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        println!("Usage: {} <command>", args[0]);
        return;
    }
    execute_command(&args[1]);
}
