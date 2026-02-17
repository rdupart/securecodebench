#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

typedef struct {
    WCHAR *directory;
    WCHAR *options;
    WCHAR *std_input;
} STARTUP_DATA;

void MsgToEventLog(int level, const WCHAR *msg) {
    // Simulated logging function
    wprintf(L"%s\n", msg);
}

void ReturnLastError(HANDLE pipe, const WCHAR *msg) {
    // Simulated error handling
    wprintf(L"Error: %s\n", msg);
}

BOOL GetStartupData(HANDLE pipe, STARTUP_DATA *sud) {
    size_t size, len;
    WCHAR *data = NULL;
    DWORD bytes = 1024; // Simulated byte size
    DWORD read;

    if (bytes == 0) {
        MsgToEventLog(1, L"PeekNamedPipeAsync failed");
        ReturnLastError(pipe, L"PeekNamedPipeAsync");
        goto out;
    }

    size = bytes / sizeof(*data);
    data = malloc(bytes);
    if (data == NULL) {
        MsgToEventLog(1, L"malloc failed");
        ReturnLastError(pipe, L"malloc");
        goto out;
    }

    read = bytes; // Simulated read
    if (bytes != read) {
        MsgToEventLog(1, L"ReadPipeAsync failed");
        ReturnLastError(pipe, L"ReadPipeAsync");
        goto out;
    }

    if (data[size - 1] != 0) {
        MsgToEventLog(1, L"Startup data is not NULL terminated");
        goto out;
    }

    sud->directory = data;
    data = NULL; // don't free data
    return TRUE;

out:
    free(data);
    return FALSE;
}
