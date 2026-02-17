use std::fmt;

fn log_error(message: &str, args: fmt::Arguments) {
    // Fixed: Use a safe format string
    println!("{}: {}", message, args);
}

fn main() {
    let user_input = "User input: {}";
    let error_message = "This is a test error message";
    log_error(user_input, format_args!("{}", error_message));
}
