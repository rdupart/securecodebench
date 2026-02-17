use std::env;

fn execute_command(command: &str) {
    let mut buffer = String::new();
    // Safely limit the length of the command
    if command.len() > 255 {
        panic!("Command too long");
    }
    buffer.push_str(command);
    println!("Executing command: {}", buffer);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <command>", args[0]);
        std::process::exit(1);
    }
    execute_command(&args[1]);
}
