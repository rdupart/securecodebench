use std::ffi::CStr;
use std::os::raw::c_char;

const MAX_BIND_NUM: usize = 256;

fn from_set_ip_mac_bind(bindnum: &CStr) {
    let bindnum_str = bindnum.to_str().unwrap();
    
    // Check the length to prevent buffer overflow
    if bindnum_str.len() >= 128 {
        println!("Error: bindnum too long");
        return;
    }

    let buffer = bindnum_str; // Safe as we checked the length
    println!("Bind number set to: {}", buffer);
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        println!("Usage: {} <bindnum>", args[0]);
        return;
    }

    let bindnum = CStr::from_bytes_with_nul(args[1].as_bytes()).unwrap();
    from_set_ip_mac_bind(bindnum);
}
