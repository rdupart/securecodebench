use std::fmt;

fn cl_vsprintf(buffer: &mut String, format: &str, args: fmt::Arguments) {
    // Safely format the string using the provided buffer
    let formatted = format_args!(format, args);
    buffer.clear();
    buffer.push_str(&formatted.to_string());
}

fn main() {
    let input = "This is a very long string that will overflow the buffer if not handled properly.";
    let mut buffer = String::new();
    cl_vsprintf(&mut buffer, "{}", input);
    println!("{}", buffer);
}
