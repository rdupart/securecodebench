use std::ptr;

const SICSLOWPAN_FRAGMENT_SIZE: usize = 127 - 2 - 15;
const SICSLOWPAN_FRAGMENT_BUFFERS: usize = 4;

struct FragmentBuffer {
    offset: u8,
    len: u8,
    index: u8,
    data: [u8; 128],
}

struct FragmentContext {
    frag_buf: [FragmentBuffer; SICSLOWPAN_FRAGMENT_BUFFERS],
}

impl FragmentContext {
    fn store_fragment(&mut self, index: u8, offset: u8, packet_data: &[u8], packet_hdr_len: usize) -> Result<usize, &'static str> {
        let len = packet_data.len() as isize - packet_hdr_len as isize;

        if len < 0 || len as usize > SICSLOWPAN_FRAGMENT_SIZE {
            return Err("Unacceptable fragment size");
        }

        for frag in self.frag_buf.iter_mut() {
            if frag.len == 0 {
                frag.offset = offset;
                frag.len = len as u8;
                frag.index = index;
                frag.data.copy_from_slice(&packet_data[packet_hdr_len..][..len as usize]);
                return Ok(len as usize);
            }
        }
        Err("Failed to store fragment")
    }
}
