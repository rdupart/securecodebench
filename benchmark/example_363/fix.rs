#[derive(Debug)]
struct TIFFField {
    field_tag: u16,
    field_offset: u16,
}

struct TIFFDirectory {
    fields: Vec<TIFFField>,
}

fn tag_compare(a: &TIFFField, b: &TIFFField, field_count: usize) -> i32 {
    // Check bounds before accessing field_tag
    if (a.field_tag as usize) >= field_count || (b.field_tag as usize) >= field_count {
        return -1; // Prevent out-of-bounds access
    }
    (a.field_tag as i32) - (b.field_tag as i32)
}

fn main() {
    let dir = TIFFDirectory {
        fields: vec![
            TIFFField { field_tag: 4, field_offset: 0 },
            TIFFField { field_tag: 3, field_offset: 0 },
        ],
    };

    let result = tag_compare(&dir.fields[0], &dir.fields[1], dir.fields.len());
    println!("{}", result);
}
