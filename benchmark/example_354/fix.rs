use openssl::bn::BigNum;
use openssl::bio::{Bio, BioMethod};
use openssl::asn1::Asn1Object;

fn fixed_function(bio: &mut Bio, obj: &Asn1Object) -> i32 {
    let obj_txt = obj.to_string().unwrap(); // Safe conversion to string
    bio.write_all(obj_txt.as_bytes()).unwrap(); // Safe output handling
    bio.write_all(b"\n").unwrap();

    1
}
