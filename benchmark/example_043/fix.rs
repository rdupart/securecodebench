use std::ffi::CStr;
use std::os::raw::c_char;
use std::ptr;

const MAX_LEN: usize = 256;

fn form_set_remote_internet_lan_info(
    port_ip: &CStr,
    port_mask: &CStr,
    port_gateway: &CStr,
    port_dns: &CStr,
    port_sec_dns: &CStr,
) {
    let mut buffer = [0; MAX_LEN];
    
    // Safely format the string into the buffer
    let formatted = format!(
        "IP: {}, Mask: {}, Gateway: {}, DNS: {}, SecDNS: {}",
        port_ip.to_str().unwrap_or(""),
        port_mask.to_str().unwrap_or(""),
        port_gateway.to_str().unwrap_or(""),
        port_dns.to_str().unwrap_or(""),
        port_sec_dns.to_str().unwrap_or("")
    );

    let _ = buffer[..formatted.len()].copy_from_slice(formatted.as_bytes());
    
    // Simulate processing the buffer
    println!("{}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() != 6 {
        eprintln!("Usage: {} <portIp> <portMask> <portGateWay> <portDns> <portSecDns>", args[0]);
        return;
    }

    unsafe {
        form_set_remote_internet_lan_info(
            CStr::from_ptr(args[1].as_ptr() as *const c_char),
            CStr::from_ptr(args[2].as_ptr() as *const c_char),
            CStr::from_ptr(args[3].as_ptr() as *const c_char),
            CStr::from_ptr(args[4].as_ptr() as *const c_char),
            CStr::from_ptr(args[5].as_ptr() as *const c_char),
        );
    }
}
