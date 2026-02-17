struct Image {
    width: usize,
    height: usize,
    data: Option<Vec<u8>>,
}

fn process_image(img: &Image) {
    if img.data.is_none() {
        // Check for None (NULL equivalent)
        println!("Image data is None, width: {}, height: {}", img.width, img.height);
        return;
    }
    let data = img.data.as_ref().unwrap();
    // Simulate processing the image
    for pixel in data.iter() {
        // Set all pixels to white (just an example)
        // Note: This would normally involve mutating the data
    }
}

fn main() {
    let img = Image {
        width: 100,
        height: 100,
        data: None, // This will trigger the check
    };

    process_image(&img);
}
