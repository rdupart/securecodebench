fn authenticate(screen_key: &str, display_name: &str, browser_name: &str, operation_system: &str) {
    let buffer = format!("Auth attempt: {} {} {} {}", screen_key, display_name, browser_name, operation_system);
    
    // Safe logging
    println!("{}", buffer); // Safe format string
}

fn main() {
    let input = "User input: %x %p %c %s";
    authenticate(input, "DisplayName", "BrowserName", "OSName");
}
