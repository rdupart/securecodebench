#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parseFontFaceSrc(const char *src);

int main() {
    // This input is crafted to exceed the buffer size
    const char *fontSrc = "font1.ttf,font2.ttf,font3.ttf,font4.ttf,font5.ttf,font6.ttf,font7.ttf,font8.ttf,font9.ttf,font10.ttf,font11.ttf";
    parseFontFaceSrc(fontSrc); // This should trigger the vulnerability
    return 0;
}
