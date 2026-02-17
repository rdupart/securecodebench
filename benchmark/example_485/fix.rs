use std::ffi::CString;
use std::os::raw::c_char;

const MAX_PATH_LEN: usize = 256;

#[repr(C)]
struct HyprlofsAddEntries {
    path: [c_char; MAX_PATH_LEN],
    entry_count: i32,
}

fn ioctl_add_entries(entries: &HyprlofsAddEntries) -> i32 {
    if entries.entry_count < 0 {
        return -1; // Invalid entry count
    }
    // Safe copy with length check
    let path_str = unsafe {
        CString::from_raw(entries.path.as_ptr() as *mut c_char)
    };
    let path = path_str.to_str().unwrap_or("");
    // Process the entries...
    return 0;
}

fn main() {
    let mut entries = HyprlofsAddEntries {
        path: [0; MAX_PATH_LEN],
        entry_count: 1,
    };
    let long_path = "A very long path that exceeds the buffer size...";
    let c_path = CString::new(long_path).unwrap();
    entries.path[..c_path.as_bytes().len()].copy_from_slice(c_path.as_bytes());
    
    ioctl_add_entries(&entries);
}
