struct H264Context {
    num_slices: usize,
    num_threads: usize,
}

fn h264_slice_header_init(h: &H264Context) {
    if h.num_threads > h.num_slices {
        eprintln!("Error: num_threads cannot exceed num_slices");
        return; // Early exit to prevent out-of-bounds access
    }

    let slices: Vec<usize> = vec![0; h.num_slices];

    for i in 0..h.num_threads {
        slices[i] = i; // Safe now, as we validated the sizes
    }
}

fn main() {
    let ctx = H264Context { num_slices: 3, num_threads: 2 }; // Valid counts
    h264_slice_header_init(&ctx);
}
