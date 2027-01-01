#pragma once
// The memory functions of the C library, and what the game and its libraries use in their place, which takes memory from the MemoryManager.
// Included at the end of memorymanager.h.

#include "bscore/memorymanager.h"
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

inline void *ourMalloc(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize); }

inline void *ourCalloc(size_t auiCount, size_t auiSize) {
    size_t uiBytes = auiSize * auiCount;
    void *pMem = MemoryManager::Instance().Allocate(uiBytes);
    memset(pMem, 0, uiBytes);
    return pMem;
}

inline void *ourRealloc(void *apMem, size_t auiSize) { return MemoryManager::Instance().Reallocate(apMem, auiSize); }
inline void ourFree(void *apMem) { MemoryManager::Instance().Deallocate(apMem); }

// For zlib, which passes a pointer of its user first.
inline void *simpleMalloc(void *, unsigned int auiCount, unsigned int auiSize) {
    return MemoryManager::Instance().Allocate(auiCount * auiSize);
}

inline void simpleFree(void *, void *apMem) { MemoryManager::Instance().Deallocate(apMem); }

inline void *ourMemalign(unsigned int auiAlignment, size_t auiSize) {
    return MemoryManager::Instance().AllocateAligned(auiSize, auiAlignment);
}

inline void *ourMemalignRealloc(void *apMem, unsigned int auiAlignment, size_t auiSize) {
    if (apMem)
        return MemoryManager::Instance().ReallocateAligned(apMem, auiSize, auiAlignment);
    return nullptr;
}

inline void ourMemalignFree(void *apMem) {
    if (apMem)
        MemoryManager::Instance().DeallocateAligned(apMem);
}

// The functions of the C library themselves.
inline void *OriginalMalloc(size_t auiSize) { return malloc(auiSize); }
inline void OriginalFree(void *apMem) { free(apMem); }
inline void *OriginalAlignedMalloc(size_t auiSize, size_t auiAlignment) { return _aligned_malloc(auiSize, auiAlignment); }
inline void OriginalAlignedFree(void *apMem) { _aligned_free(apMem); }
inline size_t Originalmsize(const void *apMem) { return _msize(const_cast<void *>(apMem)); }

#include "bscore/newoverloads.inl"
