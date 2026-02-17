use std::env;

fn handle_telnet_login() {
    if let Ok(greeting) = env::var("ipcom.shell.greeting") {
        // Safe print using format string
        println!("{}", greeting); // Prevents format string vulnerability
    } else {
        println!("Welcome to IPCOMShell!");
    }
}

fn main() {
    handle_telnet_login();
}
