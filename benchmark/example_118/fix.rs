struct Buffer {
    data: String,
}

fn safe_example() {
    let buf = Buffer {
        data: String::from("This is a test string."),
    };

    // Use the data safely
    println!("{}", buf.data);
    // No need to manually free memory, Rust handles it
}

fn main() {
    safe_example();
}
