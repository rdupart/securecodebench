use std::ffi::CString;
use std::ptr;

struct Certificate {
    subject_alternate_names: Vec<CString>,
}

impl Certificate {
    fn import_certificate(&mut self, new_count: usize) {
        self.subject_alternate_names.resize(new_count, CString::new("").unwrap());
        for i in 0..new_count {
            self.subject_alternate_names[i] = CString::new("example.com").unwrap();
        }
    }
}

fn main() {
    let mut cert = Certificate {
        subject_alternate_names: Vec::new(),
    };
    cert.import_certificate(10);
}
