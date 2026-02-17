use std::ffi::CString;
use std::ptr;

fn ecryptfs_uid_hash(uid: u32) -> Option<CString> {
    let hash = format!("hash_{}", uid);
    CString::new(hash).ok()
}

fn example_function(uid: u32) {
    if let Some(hash_value) = ecryptfs_uid_hash(uid) {
        println!("Hash: {:?}", hash_value);
    }
}
