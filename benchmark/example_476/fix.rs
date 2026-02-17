use std::ffi::CStr;
use std::os::raw::c_char;

fn process_document(doc: &CStr) {
    let buffer_size = 256;
    let mut buffer = [0u8; buffer_size];
    
    // Safely copy the document into the buffer
    let doc_bytes = doc.to_bytes_with_nul();
    let len = doc_bytes.len().min(buffer_size - 1);
    buffer[..len].copy_from_slice(&doc_bytes[..len]);
    buffer[len] = 0; // Ensure null termination

    println!("Processed document: {}", CStr::from_bytes_with_nul(&buffer).unwrap().to_string_lossy());
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: <program> <document>");
        std::process::exit(1);
    }
    let doc = CStr::from_bytes_with_nul(args[1].as_bytes()).expect("Invalid CStr");
    process_document(doc);
}
