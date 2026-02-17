struct Buffer {
    data: Option<String>,
}

fn safe_example() {
    let mut buf = Buffer {
        data: Some("Hello, World!".to_string()),
    };

    // Safely drop the data
    buf.data = None; // Prevent use after free

    // Check if data is Some before accessing
    if let Some(ref data) = buf.data {
        println!("{}", data);
    } else {
        println!("Buffer has been freed.");
    }
}

fn main() {
    safe_example();
}
