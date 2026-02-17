struct Buffer {
    data: Option<Vec<i32>>,
}

fn process_buffer(buf: &Buffer) {
    if let Some(ref data) = buf.data {
        for &value in data.iter() {
            println!("{}", value);
        }
    } else {
        println!("Buffer data is None or size is invalid.");
    }
}

fn main() {
    let buf = Buffer { data: None }; // This will not cause a NULL pointer dereference

    process_buffer(&buf);
}
