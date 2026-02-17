#include <stdio.h>
#include <string.h>

static const char * const LOC_GRANDFATHERED[] = {
    "art-lojban", "i-klingon", "i-lux", "i-navajo", "no-bok", "no-nyn",
    "cel-gaulish", "en-GB-oed", "i-ami", NULL
};

static char* getPreferredTag(const char* gf_tag) {
    // Vulnerable logic that may cause out-of-bounds read
    return NULL; // Simulating a failure to find a tag
}

int main() {
    char *tag = "invalid-tag"; // This should trigger the vulnerability
    char *preferred = getPreferredTag(tag);
    printf("Preferred tag: %s\n", preferred); // This may cause a crash
    return 0;
}
