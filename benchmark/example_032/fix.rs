use std::ffi::CStr;
use std::os::raw::c_char;

const MAX_SCAN_LIST_SIZE: usize = 256;

fn set_dlna_cfg(scan_list: &CStr) {
    let mut buffer = [0u8; 128]; // Fixed buffer size
    let scan_list_str = scan_list.to_string_lossy();
    let formatted = format!("Scan List: {}", scan_list_str);
    let bytes = formatted.as_bytes();
    
    if bytes.len() < buffer.len() {
        buffer[..bytes.len()].copy_from_slice(bytes);
        println!("{}", String::from_utf8_lossy(&buffer));
    } else {
        println!("Error: Scan list is too long");
    }
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: {} <scanList>", args[0]);
        return;
    }
    let scan_list = CStr::from_bytes_with_nul(args[1].as_bytes()).unwrap();
    set_dlna_cfg(scan_list);
}
