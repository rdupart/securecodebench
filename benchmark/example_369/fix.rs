fn read_resource_long(p: &[u8], quantum: &mut u32) -> &[u8] {
    *quantum = ((p[0] as u32) << 24) | ((p[1] as u32) << 16) | ((p[2] as u32) << 8) | (p[3] as u32);
    &p[4..]
}

fn read_resource_short(p: &[u8], quantum: &mut u16) -> &[u8] {
    *quantum = ((p[0] as u16) << 8) | (p[1] as u16);
    &p[2..]
}

fn process_data(directory: &[u8], entry: usize) {
    let q = &directory[2 + (12 * entry)..];
    if q.len() < 12 {
        return;  // Prevent out-of-bounds access
    }
    // Further processing...
}

fn main() {
    let data: [u8; 8] = [0, 1, 2, 3, 4, 5, 6, 7];
    let mut quantum: u32 = 0;
    read_resource_long(&data, &mut quantum);
}
