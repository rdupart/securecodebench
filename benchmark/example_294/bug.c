#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/vfio.h>

struct vfio_pci_irq_ctx {
    // Context structure for IRQ
};

struct vfio_device {
    struct vfio_pci_irq_ctx *ctx;
};

int allocate_irq_context(struct vfio_device *vdev, int nvec) {
    if (!is_irq_none(vdev))
        return -EINVAL;

    vdev->ctx = kzalloc(nvec * sizeof(struct vfio_pci_irq_ctx), GFP_KERNEL);
    if (!vdev->ctx)
        return -ENOMEM;

    return 0;
}
