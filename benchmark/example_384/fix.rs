use openssl::base64;

fn fixed_encode(input: &[u8]) {
    let output_len = (input.len() + 2) / 3 * 4;

    // Check for potential overflow
    if output_len < input.len() {
        eprintln!("Input length too large, potential overflow detected");
        return;
    }

    let mut output = vec![0u8; output_len];
    let encoded_len = base64::encode_block(input, &mut output).unwrap();
    output.truncate(encoded_len);
}

fn main() {
    let data = b"This is a test string for encoding.";
    fixed_encode(data);
}
