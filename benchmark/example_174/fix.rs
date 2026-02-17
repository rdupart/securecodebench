use std::fmt;

fn safe_format(format: &str, args: fmt::Arguments) {
    let safe_format_str = "{}"; // Only allow string output
    let formatted = format_args!(safe_format_str, args);
    println!("{}", formatted);
}

fn main() {
    let user_input = "Hello, World!";
    safe_format(user_input, format_args!("{}"));
}
