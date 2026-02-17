fn process_device_name(device_name: &str) {
    let buffer = format!("{}", device_name); // Safe formatting
    println!("Device name: {}", buffer);
}

fn main() {
    let malicious_device_name = "%x %x %x %x";
    process_device_name(malicious_device_name);
}
