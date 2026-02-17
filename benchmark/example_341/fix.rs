struct Ring {
    rx_buffersize: usize,
    frameoffset: usize,
}

struct Meta {
    dmaaddr: u64,
}

fn dma_rx(ring: &Ring, meta: &Meta, len: usize) {
    let dmaaddr = meta.dmaaddr;

    if len + ring.frameoffset > ring.rx_buffersize {
        // The data did not fit into one descriptor buffer
        // and is split over multiple buffers.
        // This should never happen, as we try to allocate buffers
        println!("Buffer overflow risk!");
    }

    // Logic to recycle buffer
}
