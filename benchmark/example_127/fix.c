#include <iostream>
#include <cstring>

class VNCSConnectionST {
public:
    void fence(int flags, int len, const char* data) {
        int fenceFlags = flags & (fenceFlagBlockBefore | fenceFlagBlockAfter | fenceFlagSyncNext);
        fenceDataLen = len;
        delete[] fenceData; // Fixed line
        fenceData = nullptr; // Prevents use-after-free
        if (len > 0) {
            fenceData = new char[len];
            memcpy(fenceData, data, len);
        }
    }

private:
    char* fenceData = nullptr;
    int fenceDataLen = 0;
    static const int fenceFlagBlockBefore = 1;
    static const int fenceFlagBlockAfter = 2;
    static const int fenceFlagSyncNext = 4;
};
