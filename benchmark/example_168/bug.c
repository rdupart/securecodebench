#include <stdio.h>
#include <string.h>

static const char * const LOC_GRANDFATHERED[] = {
    "art-lojban", "i-klingon", "i-lux", "i-navajo", "no-bok", "no-nyn",
    "cel-gaulish", "en-GB-oed", "i-ami", NULL
};

static char* getPreferredTag(const char* gf_tag) {
    char* result = NULL;
    int grOffset = 0;
    // Vulnerable logic that may cause out-of-bounds read
    return result;
}

int main() {
    char *tag = "art-lojban";
    char *preferred = getPreferredTag(tag);
    printf("Preferred tag: %s\n", preferred);
    return 0;
}
