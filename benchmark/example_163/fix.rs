fn authenticate(username: &str) {
    let message = format!("User {} authenticated", username);
    println!("{}", message); // Safe: using format! macro
}

fn main() {
    // Simulate an authentication request with a safe username
    let safe_username = "user123";
    authenticate(safe_username);
}
