use std::alloc::{alloc, dealloc, Layout};
use std::ptr;

struct MP4_Box_data_string {
    psz_text: *mut u8,
}

struct MP4_Box {
    i_size: usize,
    data: MP4_Box_data_string,
}

fn fixed_function(p_box: &mut MP4_Box) {
    if p_box.i_size < 8 {
        return;
    }

    let layout = Layout::from_size_align(p_box.i_size + 1 - 8, 1).unwrap();
    unsafe {
        p_box.data.psz_text = alloc(layout);
        if p_box.data.psz_text.is_null() {
            return;
        }
    }
}
