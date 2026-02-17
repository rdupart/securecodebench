struct Buffer {
    data: Option<Vec<i32>>,
}

fn process_buffer(buf: &Buffer) {
    if let Some(ref data) = buf.data {
        for &value in data {
            println!("{}", value);
        }
    } else {
        println!("Buffer data is None or size is zero.");
    }
}

fn main() {
    let buf = Buffer { data: None }; // Simulating a NULL pointer

    process_buffer(&buf);
}
