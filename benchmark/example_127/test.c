#include <iostream>
#include <cstring>

int main() {
    VNCSConnectionST conn;
    const char* data = "test data";
    conn.fence(3, 9, data); // First call, should work fine
    conn.fence(3, 9, data); // Second call, should not crash
    return 0;
}
