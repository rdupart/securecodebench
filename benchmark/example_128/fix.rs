struct Image {
    data: Option<Vec<i32>>,
}

fn process_image(img: &mut Image) {
    img.data = Some(vec![0; 10]);
    // Simulate some processing
    if let Some(ref mut data) = img.data {
        for i in 0..data.len() {
            data[i] = i as i32;
        }
    }
    img.data = None; // Safely drop the data
}

fn main() {
    let mut img = Image { data: None };
    process_image(&mut img);
}
