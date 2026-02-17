use std::ffi::CStr;
use std::os::raw::c_char;

fn process_pdf(pdf_data: &CStr) {
    let length = pdf_data.to_bytes().len();
    let mut buffer = [0u8; 256];

    if length >= buffer.len() {
        // Prevent buffer overflow by truncating the input
        println!("Input too large, truncating to {} bytes", buffer.len() - 1);
        let truncated_length = buffer.len() - 1;
        buffer[..truncated_length].copy_from_slice(&pdf_data.to_bytes()[..truncated_length]);
        buffer[truncated_length] = 0; // Null-terminate the buffer
    } else {
        buffer[..length].copy_from_slice(pdf_data.to_bytes());
        buffer[length] = 0; // Null-terminate the buffer
    }

    // Process the buffer (omitted for brevity)
    println!("Processed PDF data: {:?}", CStr::from_bytes_with_nul(&buffer).unwrap());
}

fn main() {
    let pdf_data = std::ffi::CString::new("Sample PDF data").unwrap();
    process_pdf(&pdf_data);
}
