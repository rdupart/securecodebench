fn php_escape_html_entities_ex(input: &str) -> Result<String, &'static str> {
    let len = input.len();
    if len > (usize::MAX / 6) {
        return Err("Input too long");
    }
    
    let mut output = String::with_capacity(len * 6);
    
    for c in input.chars() {
        match c {
            '<' => output.push_str("&lt;"),
            '>' => output.push_str("&gt;"),
            '&' => output.push_str("&amp;"),
            _ => output.push(c),
        }
    }
    
    Ok(output)
}

fn main() {
    let input = "This is a test <string> with & special characters.";
    match php_escape_html_entities_ex(input) {
        Ok(output) => println!("{}", output),
        Err(e) => eprintln!("{}", e),
    }
}
