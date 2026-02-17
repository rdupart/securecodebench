#include <stdio.h>
#include <windows.h>

void trigger_vulnerability() {
    HKEY hKey;
    // Simulate opening a registry key that could contain a large value
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\MyApp", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        // This would be a crafted value that exceeds the buffer size
        // In practice, this would be done via a malicious registry modification
        // Here we just call the function to simulate the vulnerability
        RtlQueryRegistryValues(hKey, "SystemDefaultEUDCFont");
        RegCloseKey(hKey);
    }
}

int main() {
    trigger_vulnerability();
    return 0;
}
