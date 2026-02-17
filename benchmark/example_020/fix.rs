fn png_rgb_to_gray(rgb: &[u8], gray: &mut [u8], width: usize, height: usize) {
    assert!(rgb.len() >= width * height * 3);
    assert!(gray.len() >= width * height);

    for i in 0..(width * height) {
        gray[i] = (rgb[i * 3] * 299 + rgb[i * 3 + 1] * 587 + rgb[i * 3 + 2] * 114) / 1000;
    }
}

fn main() {
    let width = 10;
    let height = 10;
    let rgb: Vec<u8> = vec![0; width * height * 3]; // Simulated RGB data
    let mut gray: Vec<u8> = vec![0; width * height];

    png_rgb_to_gray(&rgb, &mut gray, width, height);
}
