fn process_certificate_list(num_certificates: i32) {
    // Check for potential underflow
    if num_certificates < 0 {
        println!("Invalid number of certificates: {}", num_certificates);
        return;
    }

    // Ensure that total_size won't overflow
    if num_certificates > (i32::MAX / 100) {
        println!("Number of certificates too large: {}", num_certificates);
        return;
    }

    let total_size = (0..num_certificates).map(|_| 100).sum::<i32>();
    println!("Processed {} certificates, total size: {}", num_certificates, total_size);
}

fn main() {
    process_certificate_list(1_000_000); // Safe input
}
