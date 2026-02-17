fn copy_ctb_to_hv(src: &[i32], dst: &mut [i32]) {
    for (i, &value) in src.iter().enumerate() {
        dst[i] = value;
    }
}

fn hevc_write_frame(width: i32, height: i32, data: &[i32]) {
    if width <= 0 || height <= 0 {
        return;
    }

    let size = width * height;

    // Prevent integer underflow
    if size <= 0 {
        return;
    }

    let mut buffer = vec![0; size as usize];
    copy_ctb_to_hv(data, &mut buffer);
    // Process buffer...
}

fn main() {
    let data = [1, 2, 3, 4];
    hevc_write_frame(2, 2, &data); // Valid call
}
