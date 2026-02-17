struct Page {
    dirty: bool,
    zone: usize,
}

fn migrate_page(new_page: &mut Page, old_page: &Page) {
    let old_zone = old_page.zone;
    let new_zone = new_page.zone;

    if old_page.dirty {
        new_page.dirty = true;
    }

    if new_zone != old_zone {
        // Update zone statistics here.
    }
}
