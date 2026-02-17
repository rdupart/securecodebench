#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FONTS 10
#define MAX_FONT_NAME_LENGTH 256

typedef struct {
    char fontName[MAX_FONT_NAME_LENGTH];
} FontFace;

void parseFontFaceSrc(const char *src) {
    FontFace fonts[MAX_FONTS];
    int fontCount = 0;

    // Simulating parsing of font source
    char *token = strtok((char *)src, ",");
    while (token != NULL && fontCount < MAX_FONTS) {
        // Fixed: Added bounds checking on font name length
        if (strlen(token) < MAX_FONT_NAME_LENGTH) {
            strcpy(fonts[fontCount].fontName, token);
            fontCount++;
        } else {
            fprintf(stderr, "Font name too long: %s\n", token);
        }
        token = strtok(NULL, ",");
    }

    // Output parsed font names
    for (int i = 0; i < fontCount; i++) {
        printf("Font %d: %s\n", i, fonts[i].fontName);
    }
}

int main() {
    const char *fontSrc = "font1.ttf,font2.ttf,font3.ttf,font4.ttf,font5.ttf,font6.ttf,font7.ttf,font8.ttf,font9.ttf,font10.ttf,font11.ttf";
    parseFontFaceSrc(fontSrc);
    return 0;
}
