struct MpegtsSection {
    data: Vec<u8>,
}

fn gst_mpegts_section_new(buffer: &[u8]) -> Option<MpegtsSection> {
    if buffer.len() < 2 {
        return None; // Not enough data to read size
    }

    let size = buffer[1] as usize; // Assume the second byte indicates size

    if size + 2 > buffer.len() {
        return None; // Prevent out-of-bounds read
    }

    let data = buffer[2..2 + size].to_vec();
    Some(MpegtsSection { data })
}
