#pragma once
#include "bscore/memorymanager.h"

// For classes of the game that hold vectors of Havok.
#define BHK_DECLARE_ALIGNED_ALLOCATOR()                                                                                                     \
    static void *operator new(unsigned __int64, void *p) { return p; }                                                                      \
    static void *operator new(unsigned __int64 blocksize) { return MemoryManager::Instance().AllocateAligned(blocksize, 16); }              \
    static void operator delete(void *, void *) {}                                                                                          \
    static void operator delete(void *ptr) { MemoryManager::Instance().DeallocateAligned(ptr); }
