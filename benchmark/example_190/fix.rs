use std::ffi::CStr;
use std::os::raw::c_char;

#[no_mangle]
pub extern "C" fn app_get(hook: *const c_char) {
    let hook_str = unsafe { CStr::from_ptr(hook).to_string_lossy() };
    let buffer = format!("{}", hook_str);
    println!("{}", buffer); // Safe usage of println!
}

fn main() {
    // Example usage
    let hook = std::ffi::CString::new("example_hook").unwrap();
    app_get(hook.as_ptr());
}
