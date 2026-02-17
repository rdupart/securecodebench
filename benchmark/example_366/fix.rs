fn sp_replace_regexp(input: &str, pattern: &str, replacement: &str) -> String {
    let input_len = input.len();
    let pattern_len = pattern.len();
    let replacement_len = replacement.len();
    
    // Calculate maximum output length
    let max_output_len = input_len + (replacement_len - pattern_len) * (input_len / pattern_len + 1);
    let mut output = String::with_capacity(max_output_len);
    
    let mut i = 0;
    while i < input_len {
        if i + pattern_len <= input_len && &input[i..i + pattern_len] == pattern {
            output.push_str(replacement);
            i += pattern_len; // Move index forward
        } else {
            output.push(input.chars().nth(i).unwrap());
            i += 1;
        }
    }
    
    output
}

fn main() {
    let input = "abcde";
    let pattern = "cd";
    let replacement = "xyz";
    let result = sp_replace_regexp(input, pattern, replacement);
    println!("Output: {}", result);
}
