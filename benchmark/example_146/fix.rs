struct GdImage {
    thick: i32,
    alpha_blending_flag: i32,
    sx: i32,
    sy: i32,
}

fn gd_calloc(num: usize, size: usize) -> *mut GdImage {
    let layout = std::alloc::Layout::from_size_align(num * size, std::mem::align_of::<GdImage>()).unwrap();
    unsafe { std::alloc::alloc(layout) as *mut GdImage }
}

fn overflow2(size: usize, value: i32) -> bool {
    value as usize > usize::MAX / size
}

fn fixed_function(sx: i32, sy: i32) {
    if overflow2(std::mem::size_of::<u8>(), sx) {
        return;
    }

    let im: *mut GdImage = gd_calloc(1, std::mem::size_of::<GdImage>());
    if im.is_null() { return; }

    let thick = unsafe { (*im).thick };

    // Further processing...
}
