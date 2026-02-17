fn safe_function(user_input: &str) {
    // Fixed: use a format specifier to prevent format string vulnerabilities
    println!("{}", user_input);
}

fn main() {
    let input = "User input: %s\n";
    safe_function(input);
}
