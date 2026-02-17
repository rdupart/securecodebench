struct Image {
    width: i32,
    height: i32,
}

struct ImgLoader {
    img: Option<Box<Image>>,
}

impl ImgLoader {
    fn get_width_height_for_image(&mut self) {
        if let Some(img) = self.img.take() {
            // Simulate resizing the image
            // Image is dropped here safely
        }
        // Check if img is None before accessing
        if let Some(img) = &self.img {
            println!("Width: {}, Height: {}", img.width, img.height);
        } else {
            println!("Image has been freed.");
        }
    }
}

fn main() {
    let mut loader = ImgLoader {
        img: Some(Box::new(Image { width: 100, height: 200 })),
    };

    loader.get_width_height_for_image();
}
