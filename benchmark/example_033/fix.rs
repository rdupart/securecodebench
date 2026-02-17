use std::ffi::CStr;
use std::os::raw::c_char;

fn handle_request(web_site_id: &CStr) {
    let mut buffer = [0u8; 64]; // Fixed-size buffer
    let id_bytes = web_site_id.to_bytes();
    let len = std::cmp::min(id_bytes.len(), buffer.len() - 1);
    buffer[..len].copy_from_slice(&id_bytes[..len]);
    buffer[len] = 0; // Null-terminate the string
    println!("Website ID: {}", CStr::from_bytes_with_nul(&buffer).unwrap().to_string_lossy());
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 2 {
        eprintln!("Usage: {} <webSiteId>", args[0]);
        return;
    }
    let web_site_id = CStr::from_bytes_with_nul(args[1].as_bytes()).unwrap();
    handle_request(web_site_id);
}
