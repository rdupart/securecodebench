struct StyleSheet {
    data: Option<String>,
}

struct CAttrArray {
    sheets: Vec<StyleSheet>,
}

impl CAttrArray {
    fn private_find(&mut self, index: usize) {
        if index >= self.sheets.len() {
            return;
        }

        let sheet = &mut self.sheets[index];
        if let Some(data) = sheet.data.take() { // Prevent use-after-free
            println!("Sheet data: {}", data);
        }
    }
}

fn main() {
    let mut array = CAttrArray {
        sheets: vec![StyleSheet { data: Some("Sample Style".to_string()) }],
    };

    array.private_find(0);
}
