#pragma once
#include "bscore/memorymanager.h"
#include <stddef.h>

enum NiMemEventType {
    NI_UNKNOWN,
    NI_OPER_NEW,
    NI_OPER_NEW_ARRAY,
    NI_OPER_DELETE,
    NI_OPER_DELETE_ARRAY,
    NI_MALLOC,
    NI_REALLOC,
    NI_ALIGNEDMALLOC,
    NI_ALIGNEDREALLOC,
    NI_FREE,
    NI_ALIGNEDFREE,
    NI_EXTERNAL_MALLOC,
    NI_EXTERNAL_REALLOC,
    NI_EXTERNAL_ALIGNEDMALLOC,
    NI_EXTERNAL_ALGINEDREALLOC,
    NI_EXTERNAL_FREE,
    NI_EXTERNAL_ALIGNEDFREE,
};

void *_NiMalloc(size_t stSizeInBytes);
void *_NiAlignedMalloc(size_t stSizeInBytes, size_t stAlignment);
void *_NiRealloc(void *pvMem, size_t stSizeInBytes);
void *_NiAlignedRealloc(void *pvMem, size_t stSizeInBytes, size_t stAlignment);
void _NiFree(void *pvMem);
void _NiAlignedFree(void *pvMem);
void *_NiExternalMalloc(size_t stSizeInBytes);
void *_NiExternalAlignedMalloc(size_t stSizeInBytes, size_t stAlignment);
void *_NiExternalRealloc(void *pvMem, size_t stSizeInBytes);
void *_NiExternalAlignedRealloc(void *pvMem, size_t stSizeInBytes, size_t stAlignment);
void _NiExternalFree(void *pvMem);
void _NiExternalAlignedFree(void *pvMem);

#define NiNew new
#define NiDelete delete
#define NiMalloc(size) _NiMalloc(size)
#define NiAlloc(T, count) ((T *)_NiMalloc(sizeof(T) * (count)))
#define NiAlignedMalloc(size, alignment) _NiAlignedMalloc(size, alignment)
#define NiAlignedAlloc(T, count, alignment) ((T *)_NiAlignedMalloc(sizeof(T) * (count), alignment))
#define NiRealloc(p, size) _NiRealloc(p, size)
#define NiAlignedRealloc(p, size, alignment) _NiAlignedRealloc(p, size, alignment)
#define NiFree(p) _NiFree(p)
#define NiAlignedFree(p) _NiAlignedFree(p)
#define NiExternalMalloc(size) _NiExternalMalloc(size)
#define NiExternalAlloc(T, count) ((T *)_NiExternalMalloc(sizeof(T) * (count)))
#define NiExternalRealloc(p, size) _NiExternalRealloc(p, size)
#define NiExternalFree(p) _NiExternalFree(p)

// In the class of an object that holds vectors: new gives memory that is aligned for them.
#define NiAlignedNewDelete \
    static void *operator new(size_t, void *ptr) { return ptr; } \
    static void *operator new(size_t blocksize) { return MemoryManager::Instance().AllocateAligned(blocksize, 16); } \
    static void operator delete(void *, void *) {} \
    static void operator delete(void *ptr) { MemoryManager::Instance().DeallocateAligned(ptr); }
