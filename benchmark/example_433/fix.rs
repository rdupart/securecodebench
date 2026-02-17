fn main() {
    // Original test case
    let _ = format!("{}", 42);

    // Fixed code that prevents memory corruption
    let _ = format!("...........{:<77777.7p}", "foo");
}
