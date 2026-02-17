fn print_message(msg: &str) {
    // Properly handle format strings to prevent vulnerabilities
    println!("{}", msg);
}

fn main() {
    let user_input = "User input: %s\n";
    print_message(user_input);
}
