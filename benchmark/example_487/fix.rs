use std::ffi::CString;
use std::os::raw::c_char;

const HYPRLOFS_ADD_ENTRIES: u64 = 0x12345678;
const MAX_PATH_LENGTH: usize = 256;

#[repr(C)]
struct HyprlofsEntry {
    path: [c_char; MAX_PATH_LENGTH],
}

fn hyprlofs_ioctl(cmd: u64, entry: &HyprlofsEntry) -> Result<(), &'static str> {
    if cmd == HYPRLOFS_ADD_ENTRIES {
        let path_length = entry.path.iter().position(|&c| c == 0).unwrap_or(MAX_PATH_LENGTH);
        if path_length >= MAX_PATH_LENGTH {
            return Err("Error: Path length exceeds maximum allowed length.");
        }
        let c_str = unsafe { CString::from_raw(entry.path.as_ptr()) };
        println!("Added entry: {}", c_str.to_string_lossy());
        return Ok(());
    }
    Err("Invalid command")
}

fn main() {
    let mut entry = HyprlofsEntry {
        path: [0; MAX_PATH_LENGTH],
    };
    let valid_path = CString::new("valid/path").unwrap();
    entry.path[..valid_path.as_bytes().len()].copy_from_slice(valid_path.as_bytes());
    hyprlofs_ioctl(HYPRLOFS_ADD_ENTRIES, &entry).unwrap();
}
