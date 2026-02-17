#include <stdio.h>
#include <stdlib.h>

struct vfio_pci_irq_ctx {
    // Placeholder for context structure
};

struct vfio_device {
    struct vfio_pci_irq_ctx *ctx;
};

int allocate_irq_context(struct vfio_device *vdev, int nvec);

int main() {
    struct vfio_device vdev;
    int nvec = INT_MAX; // Trigger potential overflow

    int result = allocate_irq_context(&vdev, nvec);
    if (result == -ENOMEM) {
        printf("Memory allocation failed as expected.\n");
    } else {
        printf("Unexpected result: %d\n", result);
    }

    return 0;
}
