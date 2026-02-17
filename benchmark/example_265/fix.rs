struct Thumbnail {
    data: Option<String>,
}

impl Thumbnail {
    fn do_get_thumb(&mut self) {
        self.data = Some("Thumbnail data".to_string());
    }

    fn get_thumbnail(&mut self) {
        if let Some(ref data) = self.data {
            println!("Thumbnail: {}", data);
            self.data = None; // Nullify the pointer after use
        }
    }
}

fn main() {
    let mut thumb = Thumbnail { data: None };
    thumb.do_get_thumb();
    thumb.get_thumbnail(); // Safe now
}
