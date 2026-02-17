struct MPEG4Frame {
    data: String,
}

fn process_frame(frame: &MPEG4Frame) {
    // Simulate processing of the frame
    println!("Processing frame data: {}", frame.data);
}

fn handle_mpeg4_data(input: &str) {
    let frame = MPEG4Frame {
        data: input.to_string(),
    };

    // Process the frame before it goes out of scope
    process_frame(&frame);
    // No manual memory management needed; frame is dropped automatically
}

fn main() {
    handle_mpeg4_data("Sample MPEG-4 data");
}
