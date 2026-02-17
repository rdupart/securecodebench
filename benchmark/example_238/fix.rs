fn gst_h264_parse_set_caps(caps: &str) {
    let len = caps.len();
    if len == 0 {
        return; // Handle empty caps case
    }
    let buffer = caps.to_string(); // Safe conversion to String

    // Process buffer...
    println!("Buffer: {}", buffer);
}

fn main() {
    let caps = "some_h264_caps";
    gst_h264_parse_set_caps(caps);
}
