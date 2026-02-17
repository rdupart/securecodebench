use std::ffi::CString;
use std::os::raw::c_char;

const MAX_FLAGS: usize = 10;

struct ArchiveEntry {
    flags: Vec<String>,
}

impl ArchiveEntry {
    fn new() -> Self {
        ArchiveEntry {
            flags: Vec::new(),
        }
    }

    fn ae_strtofflags(&mut self, input: &str) {
        for token in input.split_whitespace() {
            if self.flags.len() < MAX_FLAGS {
                self.flags.push(token.to_string());
            } else {
                println!("Too many flags");
                break; // Prevent out-of-bounds access
            }
        }
    }
}

fn main() {
    let mut entry = ArchiveEntry::new();
    entry.ae_strtofflags("flag1 flag2 flag3");
}
