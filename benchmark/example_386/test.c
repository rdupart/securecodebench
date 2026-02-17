#include <stdio.h>
#include <string.h>

struct dccp_options {
    unsigned char option_length;
};

void dccp_parse_options(struct dccp_options *opts);

int main() {
    struct dccp_options opts;
    opts.option_length = 256; // Invalid length to trigger vulnerability

    dccp_parse_options(&opts); // This should log an error and return safely
    return 0;
}
