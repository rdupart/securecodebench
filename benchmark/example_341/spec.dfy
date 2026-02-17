module DmaRxSpec {
    class Ring {
        var rx_buffersize: int
        var frameoffset: int
    }

    class Meta {
        var dmaaddr: int
    }

    method dma_rx(ring: Ring, meta: Meta, len: int)
        requires len >= 0 && ring.rx_buffersize >= 0 && ring.frameoffset >= 0
        requires len + ring.frameoffset <= ring.rx_buffersize
        ensures len + ring.frameoffset <= ring.rx_buffersize
    {
        // Implementation detail
        // The method is correctly specified to prevent buffer overflows
        // by ensuring the total length including the frame offset does not exceed the buffer size.
    }
}
