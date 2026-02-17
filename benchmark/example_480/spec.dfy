module LoadResources {
    method LoadResources(image_entry_size: int) 
        requires image_entry_size > 0
        ensures true
    {
        var size := image_entry_size - 1;
        // Since image_entry_size > 0, size is guaranteed to be non-negative
        if size < image_entry_size {
            // Safe to proceed
        } else {
            // Handle underflow (this branch is unreachable due to the requires clause)
        }
    }
}
