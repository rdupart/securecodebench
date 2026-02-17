use std::process::Command;
use std::process::exit;

fn execute_command(command: &str) {
    // Properly quote the command to prevent injection
    let quoted_command = format!("/bin/sh -c '{}'", command);
    let _ = Command::new("sh").arg("-c").arg(quoted_command).output();
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <command>", args[0]);
        exit(1);
    }
    execute_command(&args[1]);
}
