struct Image {
    data: Option<Vec<u8>>,
}

fn load_xcf_image(filename: &str) -> Image {
    let mut img = Image {
        data: Some(vec![0; 1024]), // Allocate some memory for image data
    };

    // Simulate loading image data
    if filename == "bad.xcf" {
        img.data = None; // Prevent double-free by setting to None
    }

    img
}

fn free_image(img: Image) {
    // No explicit free needed in Rust; memory is managed automatically
}

fn main() {
    let img = load_xcf_image("bad.xcf");
    free_image(img);
}
