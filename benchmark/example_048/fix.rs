struct ImageInfo {
    data: Vec<u8>,
    length: usize,
}

fn read_property_msb_long(info: &ImageInfo) -> (isize, usize) {
    (info.length as isize, info.length)
}

fn get_8bim_property(info: &ImageInfo, name: &str, resource: Option<&str>) {
    let (mut count, length) = read_property_msb_long(info);
    
    if count & 0x01 == 0 {
        count = read_property_msb_long(info).0; // Read again if needed
    }
    
    if count < 0 || count as usize > length {
        return; // Exit early to prevent overflow
    }
    
    if !name.is_empty() && name != "#" {
        if resource.is_none() || resource.unwrap() != name {
            // Safe code execution
        }
    }
}
