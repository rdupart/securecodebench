struct Image {
    width: usize,
    height: usize,
    data: Vec<u8>,
}

fn decode_extent(img: &Image, x: isize, y: isize, width: usize, height: usize) {
    if x < 0 || y < 0 || width == 0 || height == 0 {
        return; // Invalid parameters
    }

    let mut actual_width = width;
    let mut actual_height = height;

    if (x as usize) + actual_width > img.width {
        actual_width = img.width - (x as usize);
    }
    if (y as usize) + actual_height > img.height {
        actual_height = img.height - (y as usize);
    }

    for j in 0..actual_height {
        for i in 0..actual_width {
            let pixel = img.data[((y as usize) + j) * img.width + (x as usize) + i];
            // Process pixel...
        }
    }
}

fn main() {
    let img = Image {
        width: 10,
        height: 10,
        data: vec![255; 100], // Initialize image data
    };

    // Safe call
    decode_extent(&img, 5, 5, 10, 10); // No out of bounds access
}
