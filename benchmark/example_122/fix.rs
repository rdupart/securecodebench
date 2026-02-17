struct Buffer {
    data: String,
}

fn safe_example() {
    let buf = Buffer {
        data: String::from("Hello, World!"),
    };

    // Safely use the buffer
    println!("{}", buf.data);

    // No need to manually free memory; Rust handles it automatically
}

fn main() {
    safe_example();
}
