#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *data;
    size_t length;
} ImageInfo;

ssize_t ReadPropertyMSBLong(ImageInfo *info, size_t *length) {
    *length = info->length;
    return (ssize_t)info->length;
}

void Get8BIMProperty(ImageInfo *info, const char *name, char *resource) {
    size_t length = 0;
    ssize_t count;

    if ((count & 0x01) == 0)
        (void) ReadPropertyMSBLong(info, &length);
    
    count = (ssize_t) ReadPropertyMSBLong(info, &length);
    
    if ((count < 0) || ((size_t)count > length)) {
        length = 0; 
        return; // Exit early to prevent overflow
    }
    
    if ((*name != '\0') && (*name != '#'))
        if ((resource == (char *) NULL) || (strcmp(name, resource) != 0)) {
            // Safe code execution
        }
}
