struct Buffer {
    data: String,
}

fn process(buf: &Buffer) {
    println!("Processing: {}", buf.data);
}

fn fixed_function() {
    let buf = Buffer {
        data: String::from("Initial data"),
    };

    // Process before dropping the buffer
    process(&buf);
    // No need to manually free memory; Rust handles it
}

fn main() {
    fixed_function();
}
