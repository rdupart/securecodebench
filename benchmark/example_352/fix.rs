fn parse_font_face_src(src: &str) {
    const MAX_FONTS: usize = 10;
    const MAX_FONT_NAME_LENGTH: usize = 256;

    let mut fonts: Vec<String> = Vec::new();

    for token in src.split(',').take(MAX_FONTS) {
        if token.len() < MAX_FONT_NAME_LENGTH {
            fonts.push(token.to_string());
        } else {
            eprintln!("Font name too long: {}", token);
        }
    }

    for (i, font) in fonts.iter().enumerate() {
        println!("Font {}: {}", i, font);
    }
}

fn main() {
    let font_src = "font1.ttf,font2.ttf,font3.ttf,font4.ttf,font5.ttf,font6.ttf,font7.ttf,font8.ttf,font9.ttf,font10.ttf,font11.ttf";
    parse_font_face_src(font_src);
}
