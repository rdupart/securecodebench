fn authenticate(username: &str) {
    let buffer = format!("User {} logged in", username);
    println!("{}", buffer); // Safe usage of println!
}

fn main() {
    // Simulating an authentication attempt with a safe username
    authenticate("user123");
}
