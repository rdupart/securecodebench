use std::ptr;

const MAX_IRQS: usize = 256;

struct AcpiTable {
    length: u32,
    data: [u8; MAX_IRQS],
}

fn mp_override_legacy_irq(table: &AcpiTable) {
    let mut irq_data = [0u8; MAX_IRQS];

    // Ensure we do not exceed the buffer size
    if table.length as usize > MAX_IRQS {
        eprintln!("ACPI table length exceeds maximum");
        return;
    }

    // Safe copy
    unsafe {
        ptr::copy_nonoverlapping(table.data.as_ptr(), irq_data.as_mut_ptr(), table.length as usize);
    }
    
    // Process irq_data...
}
