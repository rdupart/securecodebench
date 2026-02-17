#include <linux/list.h>
#include <linux/slab.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/mutex.h>

struct pkt_node {
    struct list_head list;
    int data;
};

static LIST_HEAD(pkt_list);
static DEFINE_MUTEX(pkt_mutex);

void add_pkt(int data) {
    struct pkt_node *new_pkt = kmalloc(sizeof(struct pkt_node), GFP_KERNEL);
    new_pkt->data = data;
    mutex_lock(&pkt_mutex);
    list_add(&new_pkt->list, &pkt_list);
    mutex_unlock(&pkt_mutex);
}

void remove_pkt(struct pkt_node *pkt) {
    mutex_lock(&pkt_mutex);
    list_del(&pkt->list);
    kfree(pkt);
    mutex_unlock(&pkt_mutex);
}

void concurrent_operations(void) {
    struct pkt_node *pkt1, *pkt2;
    add_pkt(1);
    add_pkt(2);
    
    mutex_lock(&pkt_mutex);
    pkt1 = list_first_entry(&pkt_list, struct pkt_node, list);
    pkt2 = list_next_entry(pkt1, list);
    mutex_unlock(&pkt_mutex);
    
    remove_pkt(pkt1);
    remove_pkt(pkt2);
}

static int __init my_module_init(void) {
    concurrent_operations();
    return 0;
}

static void __exit my_module_exit(void) {
    // Cleanup code
}

module_init(my_module_init);
module_exit(my_module_exit);
MODULE_LICENSE("GPL");
