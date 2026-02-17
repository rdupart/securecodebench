struct RtcStatus {
    pending_eoi: u32,
    dest_map: Vec<u8>,
}

struct KvmIoapic {
    rtc_status: RtcStatus,
}

fn bitmap_zero(map: &mut [u8], size: usize) {
    for byte in &mut map[..(size + 7) / 8] {
        *byte = 0;
    }
}

fn rtc_irq_eoi_tracking_reset(ioapic: &mut KvmIoapic) {
    ioapic.rtc_status.pending_eoi = 0;
    bitmap_zero(&mut ioapic.rtc_status.dest_map, 256); // Assuming KVM_MAX_VCPU_ID is 256
}

fn main() {
    let mut ioapic = KvmIoapic {
        rtc_status: RtcStatus {
            pending_eoi: 0,
            dest_map: vec![0; 256 / 8],
        },
    };
    rtc_irq_eoi_tracking_reset(&mut ioapic);
}
