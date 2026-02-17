#include <linux/mempolicy.h>
#include <linux/vmalloc.h>
#include <linux/security.h>
#include <linux/backing-dev.h>
#include <linux/syscalls.h>
#include <linux/hugetlb.h>
#include <linux/hugetlb_cgroup.h>

struct buffer_head *head;
enum migrate_mode mode;
int extra_count;

int migrate_page(struct page *newpage, struct page *page, struct address_space *mapping) {
    struct zone *oldzone, *newzone;
    int dirty;
    int expected_count = 1 + extra_count;
    void **pslot;

    oldzone = page_zone(page);
    newzone = page_zone(newpage);

    spin_lock_irq(&mapping->tree_lock);
    pslot = radix_tree_lookup_slot(&mapping->page_tree, page_private(page));
    dirty = PageDirty(page);
    if (dirty) {
        ClearPageDirty(page);
        SetPageDirty(newpage);
    }
    radix_tree_replace_slot(pslot, newpage);
    page_unfreeze_refs(page, expected_count - 1);
    spin_unlock(&mapping->tree_lock);

    if (newzone != oldzone) {
        __dec_zone_state(oldzone, NR_FILE_PAGES);
        __inc_zone_state(newzone, NR_FILE_PAGES);
    }
    return MIGRATEPAGE_SUCCESS;
}
