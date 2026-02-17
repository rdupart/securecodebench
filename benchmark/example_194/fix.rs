fn process_lldp_message(message: &str) {
    // Properly formatted output to prevent format string vulnerability
    println!("{}", message); // Safe use of println with format specifier
}

fn main() {
    let user_input = "User provided message: %s\n"; // Simulating input
    process_lldp_message(user_input);
}
