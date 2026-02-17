use std::ffi::CStr;
use std::os::raw::c_char;

const MAX_VLAN_INFO: usize = 256;

fn form_set_remote_vlan_info(id: &CStr, vlan: &CStr, port: &CStr) {
    let mut buffer = [0u8; MAX_VLAN_INFO];
    
    // Safely format the string with truncation
    let id_str = &id.to_bytes()[..std::cmp::min(id.to_bytes().len(), 32)];
    let vlan_str = &vlan.to_bytes()[..std::cmp::min(vlan.to_bytes().len(), 32)];
    let port_str = &port.to_bytes()[..std::cmp::min(port.to_bytes().len(), 32)];
    
    let formatted = format!("ID: {}, VLAN: {}, Port: {}", 
                            std::str::from_utf8(id_str).unwrap(),
                            std::str::from_utf8(vlan_str).unwrap(),
                            std::str::from_utf8(port_str).unwrap());
    
    buffer[..formatted.len()].copy_from_slice(formatted.as_bytes());
    println!("Setting VLAN Info: {}", String::from_utf8_lossy(&buffer));
}

fn main() {
    // Example usage would go here, but for simplicity, we omit it.
}
