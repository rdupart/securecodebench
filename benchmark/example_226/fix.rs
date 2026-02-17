fn parse_measurement_request(data: &[u8]) {
    const MAX_MEASUREMENT_REQUEST_SIZE: usize = 256;

    let length = if data.len() > MAX_MEASUREMENT_REQUEST_SIZE {
        MAX_MEASUREMENT_REQUEST_SIZE
    } else {
        data.len()
    };

    let buffer: Vec<u8> = data.iter().take(length).cloned().collect();
    println!("Parsed measurement request: {:?}", String::from_utf8_lossy(&buffer));
}

fn main() {
    let request_data = vec![b'A'; 300]; // Simulate oversized data
    parse_measurement_request(&request_data);
}
