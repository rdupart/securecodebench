#include <linux/slab.h>
#include <linux/kernel.h>
#include <linux/module.h>

struct qce_request {
    int input_length;
    int output_length;
    char *input_buffer;
    char *output_buffer;
};

static int qce_process_request(struct qce_request *req) {
    // Potential integer overflow in output_length calculation
    if (req->input_length < 0) {
        return -EINVAL;
    }

    req->output_length = req->input_length * 2; // Vulnerable line

    // Allocate output buffer
    req->output_buffer = kmalloc(req->output_length, GFP_KERNEL);
    if (!req->output_buffer) {
        return -ENOMEM;
    }

    // Process the request (omitted for brevity)
    return 0;
}

MODULE_LICENSE("GPL");
