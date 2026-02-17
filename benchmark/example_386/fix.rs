struct DccpOptions {
    option_length: u8,
    // Other fields...
}

fn dccp_parse_options(opts: &DccpOptions) {
    let length = opts.option_length;

    // Fixed code: check for underflow
    if length > 255 || length == 0 {
        eprintln!("Invalid option length");
        return;
    }

    // Safe buffer read
    let buffer: [u8; 255] = [0; 255];
    let _ = &buffer[..length as usize]; // Simulate safe usage
}
