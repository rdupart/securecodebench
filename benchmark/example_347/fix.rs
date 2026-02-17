use std::ptr;
use std::ffi::CStr;
use std::os::raw::c_char;

const VAULT_GUID_SIZE: usize = 16;

#[repr(C)]
struct VaultData {
    guid: [c_char; VAULT_GUID_SIZE],
}

fn set_vault_guid(arg: *const c_char) -> Result<(), &'static str> {
    let mut data: VaultData = unsafe { std::mem::zeroed() };

    // Safely copy from user space with size limit
    let guid_slice = unsafe { std::slice::from_raw_parts(arg as *const u8, VAULT_GUID_SIZE) };
    if guid_slice.len() > VAULT_GUID_SIZE {
        return Err("Input GUID too long");
    }

    unsafe {
        ptr::copy_nonoverlapping(guid_slice.as_ptr(), data.guid.as_mut_ptr() as *mut u8, guid_slice.len());
    }

    // Process the GUID...
    Ok(())
}
