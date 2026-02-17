struct BitField {
    data: Vec<u8>,
}

fn process_bit_field(bit_field: &BitField) {
    if bit_field.data.len() > 8 {
        // Safe access to the last valid index
        let value = bit_field.data[bit_field.data.len() - 1];
        println!("BitField value: {}", value);
    }
}

fn main() {
    let bf = BitField {
        data: vec![0; 10], // Simulate a crafted ASN.1 Bit Field
    };
    
    process_bit_field(&bf);
}
