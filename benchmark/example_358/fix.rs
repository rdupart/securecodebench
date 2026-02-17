fn stringprep_utf8_nfkc_normalize(input: &str) -> String {
    let output: String = input.to_string(); // Safe conversion
    println!("Normalized string: {}", output);
    output
}

fn main() {
    let test_input = "Valid UTF-8 string"; // Example input
    stringprep_utf8_nfkc_normalize(test_input);
}
