struct Buffer {
    data: Option<String>,
}

fn safe_example() {
    let mut buf = Buffer {
        data: Some("Sensitive Data".to_string()),
    };

    // Properly dropping the data
    buf.data = None; // Prevent use-after-free

    // Safe check before accessing
    match &buf.data {
        Some(data) => println!("Data: {}", data),
        None => println!("Data has been freed."),
    }
}

fn main() {
    safe_example();
}
