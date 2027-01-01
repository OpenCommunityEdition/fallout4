#pragma once
#include <windows.h>

// Address space, and memory in it. Sizes are in bytes, and a multiple of the page size.
inline void *BSPlatformVirtualReserve(const char *, unsigned __int64 auiSize, bool, unsigned int, bool) {
    return VirtualAlloc(nullptr, auiSize, MEM_RESERVE, PAGE_READWRITE);
}

inline bool BSPlatformVirtualCommit(const char *, void *apMem, unsigned __int64 auiSize, unsigned int, bool) {
    return VirtualAlloc(apMem, auiSize, MEM_COMMIT, PAGE_READWRITE) != nullptr;
}

inline bool BSPlatformVirtualDeCommit(void *apMem, unsigned __int64 auiSize) { return VirtualFree(apMem, auiSize, MEM_DECOMMIT) == TRUE; }
inline void BSPlatformVirtualFree(void *apMem) { VirtualFree(apMem, 0, MEM_RELEASE); }
