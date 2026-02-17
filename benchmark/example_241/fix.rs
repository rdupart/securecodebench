use std::ffi::CString;
use std::ptr;
use winapi::um::winreg::RegOpenKeyExA;
use winapi::um::winreg::RegQueryValueExA;
use winapi::um::winnt::KEY_READ;
use winapi::shared::minwindef::{HKEY, LPBYTE, DWORD};

const MAX_VALUE_LENGTH: usize = 1024;

fn rtl_query_registry_values(h_key: HKEY, value_name: &str) {
    let mut buffer: [u8; MAX_VALUE_LENGTH] = [0; MAX_VALUE_LENGTH];
    let mut buffer_size: DWORD = buffer.len() as DWORD;

    let c_value_name = CString::new(value_name).unwrap();
    unsafe {
        if RegQueryValueExA(h_key, c_value_name.as_ptr(), ptr::null_mut(), ptr::null_mut(), buffer.as_mut_ptr(), &mut buffer_size) == 0 {
            if buffer_size < MAX_VALUE_LENGTH as DWORD {
                println!("Registry Value: {:?}", String::from_utf8_lossy(&buffer[..buffer_size as usize]));
            } else {
                println!("Buffer overflow prevented: data too large.");
            }
        } else {
            println!("Failed to read registry value.");
        }
    }
}

fn main() {
    // Example usage (omitted for brevity)
}
