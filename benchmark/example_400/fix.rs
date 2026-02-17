fn certificate_check(serial_number: &str) {
    let length = serial_number.len();
    
    if length == 0 {
        eprintln!("Invalid length: cannot be zero");
        return; // Prevent underflow
    }
    
    let required_length = length - 1;
    let buffer = &serial_number[..required_length]; // Safe slicing
    println!("Processed serial number: {}", buffer);
}

fn main() {
    let serial = "1234567890";
    certificate_check(serial); // Normal case
    certificate_check(""); // Now safely handled
}
