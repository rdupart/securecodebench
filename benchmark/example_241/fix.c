#include <stdio.h>
#include <windows.h>

#define MAX_VALUE_LENGTH 1024

void RtlQueryRegistryValues(HKEY hKey, LPCSTR lpValueName) {
    BYTE buffer[MAX_VALUE_LENGTH];
    DWORD bufferSize = sizeof(buffer);

    // Safely read the registry value
    if (RegQueryValueExA(hKey, lpValueName, NULL, NULL, buffer, &bufferSize) == ERROR_SUCCESS) {
        // Ensure we do not exceed the buffer size
        if (bufferSize < MAX_VALUE_LENGTH) {
            printf("Registry Value: %s\n", buffer);
        } else {
            printf("Buffer overflow prevented: data too large.\n");
        }
    } else {
        printf("Failed to read registry value.\n");
    }
}

int main() {
    HKEY hKey;
    // Open a registry key (for demonstration purposes)
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\MyApp", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        RtlQueryRegistryValues(hKey, "SystemDefaultEUDCFont");
        RegCloseKey(hKey);
    }
    return 0;
}
