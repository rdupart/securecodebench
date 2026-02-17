struct XtTable {
    size: usize,
    entries: Vec<u8>,
}

impl XtTable {
    fn set_entries(&mut self, num_entries: usize) {
        let num_entries = num_entries.min(self.size);
        self.entries[..num_entries].copy_from_slice(b"A long string that fits within the allocated size");
    }
}

fn example_usage() {
    let mut table = XtTable {
        size: 10,
        entries: vec![0; 10],
    };
    
    // Safe call
    table.set_entries(20);
}
