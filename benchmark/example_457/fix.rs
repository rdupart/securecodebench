use pcre2::bytes::{Regex, RegexBuilder};

fn execute_regex(pattern: &str) {
    // Check for subroutine calls and prevent integer overflow
    if pattern.contains("(?") {
        eprintln!("Invalid pattern: subroutine calls are not allowed.");
        return;
    }

    let regex = RegexBuilder::new()
        .build(pattern)
        .expect("Failed to compile regex");

    let text = b"test string";
    let result = regex.find(text);

    match result {
        Some(m) => println!("Match found: {:?}", m),
        None => eprintln!("No match found."),
    }
}

fn main() {
    let pattern = std::env::args().nth(1).expect("Usage: <regex>");
    execute_regex(&pattern);
}
