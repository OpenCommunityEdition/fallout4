#pragma once
#include <string.h>

// Copying and setting memory with the size of the destination.
inline int BSmemmove(void *apDest, size_t auiDestSize, const void *apSource, size_t auiCount) {
    return memmove_s(apDest, auiDestSize, apSource, auiCount);
}

inline void BSmemcpy(void *apDest, size_t auiDestSize, const void *apSource, size_t auiCount) { memcpy_s(apDest, auiDestSize, apSource, auiCount); }
inline void BSmemset(void *apDest, int aiValue, size_t auiCount) { memset(apDest, aiValue, auiCount); }
