struct Buffer {
    data: Option<String>,
}

fn process(buf: &Buffer) {
    match &buf.data {
        Some(data) => println!("Processing: {}", data),
        None => println!("Buffer data is not available."),
    }
}

fn fixed_function() {
    let mut buf = Buffer { data: Some(String::from("Initial data")) };

    // Process the buffer safely
    process(&buf);

    // Clear the data before dropping the buffer
    buf.data = None;
}

fn main() {
    fixed_function();
}
