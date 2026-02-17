use std::fmt;

fn safe_function(format: &str, args: fmt::Arguments) {
    let mut buffer = String::new();
    // Use write! macro to safely format the string
    write!(&mut buffer, "{}", format_args!(format, args)).expect("Failed to write to buffer");
    println!("{}", buffer);
}

fn main() {
    let name = "World";
    safe_function("Hello {}", format_args!("{}", name));
}
