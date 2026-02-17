use std::ffi::CString;
use std::ptr;

fn fixed_printf(format: &str, input: &str) {
    let length = input.len();
    // Check for potential overflow
    if length > 1024 {
        eprintln!("Input too long");
        return;
    }
    let c_string = CString::new(input).expect("CString::new failed");
    unsafe {
        let buffer = c_string.as_ptr();
        println!("{}", format_args!("{}", buffer));
    }
}

fn main() {
    let long_input = "A".repeat(999);
    fixed_printf("%s\n", &long_input);
}
