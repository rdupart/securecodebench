struct Image {
    data: Vec<u8>,
}

fn write_ept_image(filename: &str, image: &mut Image) {
    if image.data.is_empty() {
        return;
    }

    // Simulate writing image data to a file
    std::fs::write(filename, &image.data).expect("Unable to write file");

    // Properly drop the image data
    image.data.clear(); // Prevent double free
}

fn main() {
    let mut image = Image {
        data: vec![0; 10],
    };
    
    write_ept_image("output.ept", &mut image);
}
