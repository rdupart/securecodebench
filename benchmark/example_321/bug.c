#include <stdio.h>

struct user_regset {
    int core_note_type;
    int n;
    size_t size;
    int (*active)(void *task, const struct user_regset *regset);
};

struct view {
    int n;
    struct user_regset *regsets;
};

void do_thread_regset_writeback(void *task, const struct user_regset *regset) {
    // Simulated function for writing back register set
}

void vulnerable_function(struct view *view, void *task) {
    for (int i = 1; i < view->n; ++i) {
        const struct user_regset *regset = &view->regsets[i];
        do_thread_regset_writeback(task, regset);
        if (regset->core_note_type &&
            (!regset->active || regset->active(task, regset))) {
            int ret;
            size_t size = regset->n * regset->size;
            // Further processing...
        }
    }
}
