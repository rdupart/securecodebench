struct MPEG4Frame {
    data: String,
}

fn process_frame(frame: &MPEG4Frame) {
    println!("Processing frame data: {}", frame.data);
}

fn handle_mpeg4_data(input: &str) {
    let frame = MPEG4Frame {
        data: input.to_string(),
    };

    // Process the frame before it goes out of scope
    process_frame(&frame);
    // No need to manually free memory, Rust handles it
}

fn main() {
    handle_mpeg4_data("Sample MPEG-4 Data");
}
