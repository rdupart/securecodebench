fn safe_format(input: &str) {
    // Fixed: Use a format specifier to prevent format string vulnerability
    println!("{}", input); // Input is now sanitized
}

fn bad_format_imginfo(info: &str) {
    // Another fixed function
    println!("{}", info); // Input is now sanitized
}

fn main() {
    let safe_input = "User input: safe string";
    safe_format(safe_input);
}
