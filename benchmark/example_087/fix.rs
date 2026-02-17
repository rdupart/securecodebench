struct Object {
    data: Option<String>,
}

fn safe_example() {
    let mut obj = Object { data: Some(String::from("Hello, World!")) };

    // Properly clear the data after it is no longer needed
    obj.data = None; // Prevent use-after-free
}

fn main() {
    safe_example();
}
