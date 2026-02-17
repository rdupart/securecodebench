#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define KVM_MAX_VCPUS 256

struct kvm_ioapic {
    struct {
        uint32_t pending_eoi;
        struct {
            uint8_t map[KVM_MAX_VCPUS / 8];
        } dest_map;
    } rtc_status;
};

void bitmap_zero(uint8_t *map, int size) {
    memset(map, 0, (size + 7) / 8);
}

static void rtc_irq_eoi_tracking_reset(struct kvm_ioapic *ioapic) {
    ioapic->rtc_status.pending_eoi = 0;
    bitmap_zero(ioapic->rtc_status.dest_map.map, KVM_MAX_VCPUS);
}

int main() {
    struct kvm_ioapic ioapic;
    memset(&ioapic, 0, sizeof(ioapic)); // Initialize to zero
    rtc_irq_eoi_tracking_reset(&ioapic);
    // Trigger a potential out-of-bounds access
    ioapic.rtc_status.dest_map.map[KVM_MAX_VCPUS / 8] = 1; // Out of bounds
    return 0;
}
