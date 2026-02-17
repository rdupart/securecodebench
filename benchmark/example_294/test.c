#include <stdio.h>
#include <stdlib.h>

struct vfio_pci_irq_ctx {
    // Context structure for IRQ
};

struct vfio_device {
    struct vfio_pci_irq_ctx *ctx;
};

int is_irq_none(struct vfio_device *vdev) {
    return 0; // Simulate that IRQ is not none
}

int allocate_irq_context(struct vfio_device *vdev, int nvec) {
    if (!is_irq_none(vdev))
        return -EINVAL;

    vdev->ctx = kzalloc(nvec * sizeof(struct vfio_pci_irq_ctx), GFP_KERNEL);
    if (!vdev->ctx)
        return -ENOMEM;

    return 0;
}

int main() {
    struct vfio_device vdev;
    int result = allocate_irq_context(&vdev, INT_MAX); // Trigger potential overflow
    if (result < 0) {
        printf("Failed to allocate IRQ context: %d\n", result);
    }
    return 0;
}
