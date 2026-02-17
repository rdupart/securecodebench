use std::env;

fn execute_command(command: &str) {
    // Properly format the output to avoid format string vulnerabilities
    println!("{}", command);
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <command>", args[0]);
        std::process::exit(1);
    }
    execute_command(&args[1]);
}
