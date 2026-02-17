use std::ffi::CStr;
use std::os::raw::c_char;

const MAX_REBOOT_TIME: usize = 256;

fn form_set_reboot_timer(reboot_time: &CStr) {
    let mut buffer = [0u8; MAX_REBOOT_TIME];
    let reboot_time_bytes = reboot_time.to_bytes();
    
    // Safe copy with boundary checking
    let len = reboot_time_bytes.len().min(MAX_REBOOT_TIME - 1);
    buffer[..len].copy_from_slice(&reboot_time_bytes[..len]);
    buffer[len] = 0; // Null-terminate

    println!("Reboot timer set to: {}", CStr::from_bytes_with_nul(&buffer).unwrap().to_string_lossy());
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 2 {
        eprintln!("Usage: <program> <reboot_time>");
        return;
    }
    let reboot_time = CStr::from_bytes_with_nul(args[1].as_bytes()).unwrap();
    form_set_reboot_timer(reboot_time);
}
