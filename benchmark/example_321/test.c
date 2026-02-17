#include <stdio.h>

struct user_regset {
    int core_note_type;
    int n;
    size_t size;
    int (*active)(void *task, const struct user_regset *regset);
    int (*get)(void); // Simulated get method
};

struct view {
    int n;
    struct user_regset *regsets;
};

void do_thread_regset_writeback(void *task, const struct user_regset *regset) {
    // Simulated function for writing back register set
}

int main() {
    struct user_regset regsets[2] = {
        {1, 10, sizeof(int), NULL, NULL}, // Vulnerable entry
        {1, 10, sizeof(int), NULL, (int (*)(void))1} // Safe entry
    };
    struct view v = {2, regsets};
    void *task = NULL;

    // This will trigger the vulnerability
    vulnerable_function(&v, task);
    
    return 0;
}
