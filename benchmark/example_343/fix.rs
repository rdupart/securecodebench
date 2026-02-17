pub struct ASN1Time {
    pub r#type: u8,
    pub length: usize,
    pub data: Vec<u8>,
}

pub fn x509_cmp_time(ctm: &ASN1Time) -> bool {
    let mut buff1 = vec![0u8; 24];
    let mut p = 0;
    let mut remaining = ctm.length;
    let str = &ctm.data;

    if ctm.r#type == 0x17 {
        if remaining < 11 || remaining > 17 {
            return false;
        }
        buff1[p..p + 10].copy_from_slice(&str[0..10]);
        p += 10;
        remaining -= 10;
    } else {
        if remaining < 13 {
            return false;
        }
        buff1[p..p + 12].copy_from_slice(&str[0..12]);
        p += 12;
        remaining -= 12;
    }

    if str[p] == b'Z' || str[p] == b'-' || str[p] == b'+' {
        p += 2; // Add '00'
    } else {
        if remaining < 2 {
            return false;
        }
        p += 2; // Add seconds
    }
    buff1[p] = b'Z';
    buff1[p + 1] = 0;

    true
}
