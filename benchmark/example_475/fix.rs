use std::ffi::CStr;
use std::os::raw::c_char;

fn process_document(doc: *const c_char) {
    let doc_str = unsafe { CStr::from_ptr(doc).to_string_lossy() };
    let mut buffer = [0u8; 256];
    // Safely copy the document into the buffer
    let bytes = doc_str.as_bytes();
    let len = bytes.len().min(buffer.len() - 1);
    buffer[..len].copy_from_slice(&bytes[..len]);
    buffer[len] = 0; // Ensure null-termination
    println!("Processed document: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let doc = std::ffi::CString::new("Example document content that is safe").unwrap();
    process_document(doc.as_ptr());
}
