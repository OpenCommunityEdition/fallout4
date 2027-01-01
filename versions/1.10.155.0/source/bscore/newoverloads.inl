#pragma once
// The global operators new and delete, which take their memory from the MemoryManager, and the game's own memcpy, memset and strcpy.
// Included at the end of newoverloads.h.
#include "bscore/newoverloads.h"

inline void *ourMemcpy(void *apDest, const void *apSource, size_t auiSize) {
    memcpy(apDest, apSource, auiSize);
    return apDest;
}

inline void *ourMemset(void *apDest, int aiValue, size_t auiSize) {
    memset(apDest, aiValue, auiSize);
    return apDest;
}

inline char *ourStrcpy(char *apDest, const char *apSource) { return strcpy(apDest, apSource); }

inline void *operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize); }
inline void *operator new[](size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize); }
inline void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem); }
inline void operator delete[](void *apMem) { MemoryManager::Instance().Deallocate(apMem); }
