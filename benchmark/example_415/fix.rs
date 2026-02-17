use std::ffi::CStr;
use std::os::raw::c_char;

fn process_cab_file(filename: *const c_char) {
    if filename.is_null() {
        eprintln!("Invalid filename provided.");
        return; // Prevent NULL pointer dereference
    }
    
    let c_str = unsafe { CStr::from_ptr(filename) };
    let filename_str = match c_str.to_str() {
        Ok(s) => s,
        Err(_) => {
            eprintln!("Invalid UTF-8 sequence.");
            return;
        }
    };

    if filename_str.is_empty() {
        eprintln!("Invalid filename provided.");
        return;
    }

    println!("Processing file: {}", filename_str);
    // Further processing...
}

fn main() {
    let filename = std::ffi::CString::new("example.cab").unwrap();
    process_cab_file(filename.as_ptr());
}
