use std::ffi::CString;
use std::os::raw::c_char;

fn yajl_string_decode(input: &str) {
    let buffer_size = 256;
    let mut buffer = vec![0; buffer_size];
    let input_c = CString::new(input).expect("CString::new failed");
    let formatted = format!("Decoded string: {}", input_c.to_str().unwrap());

    // Ensure we do not overflow the buffer
    let bytes = formatted.as_bytes();
    if bytes.len() < buffer_size {
        buffer[..bytes.len()].copy_from_slice(bytes);
        println!("{}", String::from_utf8_lossy(&buffer));
    } else {
        println!("Input too long to decode safely.");
    }
}

fn main() {
    let input = std::env::args().nth(1).expect("Usage: <json_string>");
    yajl_string_decode(&input);
}
