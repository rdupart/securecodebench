#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/tty.h>
#include <linux/slab.h>

struct hdlc_struct {
    struct tty_struct *tty;
    int flags;
};

static void hdlc_release(struct hdlc_struct *hdlc) {
    if (hdlc->tty) {
        tty_kref_put(hdlc->tty);
        hdlc->tty = NULL; // Potential double free if accessed again
    }
}

static void hdlc_set_line_discipline(struct tty_struct *tty, int new_ldisc) {
    struct hdlc_struct *hdlc = tty->disc_data;

    if (hdlc) {
        hdlc_release(hdlc);
        // Race condition: another thread could access hdlc after release
        hdlc->flags = new_ldisc; // Potential use-after-free
    }
}

static int hdlc_open(struct tty_struct *tty) {
    struct hdlc_struct *hdlc = kmalloc(sizeof(*hdlc), GFP_KERNEL);
    if (!hdlc)
        return -ENOMEM;

    tty->disc_data = hdlc;
    return 0;
}

MODULE_LICENSE("GPL");
