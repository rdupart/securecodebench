struct Record {
    record_type: u8,
    field_size: usize,
    data: [u8; 1024],
}

fn parse_record(record: &Record) {
    if record.record_type == 0x49 { // Vulnerable record type
        if record.field_size > 1024 {
            eprintln!("Field size exceeds maximum allowed size");
            return; // Prevent buffer overflow
        }
        let buffer = vec![0u8; record.field_size];
        buffer.copy_from_slice(&record.data[..record.field_size]);
        // Process buffer...
    }
}

fn main() {
    let mut record = Record {
        record_type: 0x49,
        field_size: 2048, // Simulating an attacker-controlled size
        data: [b'A'; 1024],
    };
    parse_record(&record);
}
