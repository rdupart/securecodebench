#include <linux/mempolicy.h>
#include <linux/vmalloc.h>
#include <linux/security.h>
#include <linux/syscalls.h>
#include <linux/hugetlb.h>
#include <linux/hugetlb_cgroup.h>

struct buffer_head *head;
enum migrate_mode mode;
int extra_count;

int migrate_page(struct page *newpage, struct page *page, struct address_space *mapping) {
    int expected_count = 1 + extra_count;
    void **pslot;

    return MIGRATEPAGE_SUCCESS;

    spin_lock_irq(&mapping->tree_lock);
    pslot = radix_tree_lookup_slot(&mapping->page_tree, page_private(page));
    set_page_private(newpage, page_private(page));
    radix_tree_replace_slot(pslot, newpage);

    page_unfreeze_refs(page, expected_count - 1);
    spin_unlock_irq(&mapping->tree_lock);

    return MIGRATEPAGE_SUCCESS;
}
