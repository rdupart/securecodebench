fn process_escape_codes(input: &str) -> String {
    let mut buffer = String::new();
    let mut chars = input.chars().peekable();

    while let Some(c) = chars.next() {
        if c == '\\' {
            if let Some(&next) = chars.peek() {
                if next == 'e' {
                    buffer.push('\u{001B}'); // Escape character
                    chars.next(); // Consume 'e'
                } else {
                    buffer.push(next);
                    chars.next(); // Consume the next character
                }
            }
        } else {
            buffer.push(c);
        }
    }
    buffer
}

fn main() {
    let test_input = "Hello\\eWorld"; // Example input
    let result = process_escape_codes(test_input);
    println!("Processed string: {}", result);
}
