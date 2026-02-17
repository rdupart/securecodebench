struct Buffer {
    data: String,
}

fn safe_example() {
    let buf = Buffer {
        data: String::from("Sensitive data"),
    };

    // Use the data before it goes out of scope
    println!("Data: {}", buf.data);
    // No need to manually free memory; Rust handles it
}

fn main() {
    safe_example();
}
