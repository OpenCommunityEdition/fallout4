#pragma once
#include "scaleform/kernel/sf_allocinfo.h"
#include "scaleform/kernel/sf_memoryheap.h"

namespace Scaleform {

class SysAllocPaged;

// The global heap, and allocation from it or from the heap that owns an address.
class Memory {
public:
    static MemoryHeap *pGlobalHeap;

    static void SetGlobalHeap(MemoryHeap *heap) { pGlobalHeap = heap; }
    static MemoryHeap *GetGlobalHeap() { return pGlobalHeap; }

    static void CreateArena(UPInt arena, SysAllocPaged *sysAlloc) { pGlobalHeap->CreateArena(arena, sysAlloc); }
    static void DestroyArena(UPInt arena) { pGlobalHeap->DestroyArena(arena); }
    static bool ArenaIsEmpty(UPInt arena) { return pGlobalHeap->ArenaIsEmpty(arena); }

    static void *Alloc(UPInt size) { return pGlobalHeap->Alloc(size); }
    static void *Alloc(UPInt size, UPInt align) { return pGlobalHeap->Alloc(size, align); }
    static void *Alloc(UPInt size, const AllocInfo &info) { return pGlobalHeap->Alloc(size, &info); }
    static void *Alloc(UPInt size, UPInt align, const AllocInfo &info) { return pGlobalHeap->Alloc(size, align, &info); }

    static void *AllocAutoHeap(const void *p, UPInt size) { return pGlobalHeap->AllocAutoHeap(p, size); }
    static void *AllocAutoHeap(const void *p, UPInt size, UPInt align) { return pGlobalHeap->AllocAutoHeap(p, size, align); }
    static void *AllocAutoHeap(const void *p, UPInt size, const AllocInfo &info) { return pGlobalHeap->AllocAutoHeap(p, size, &info); }
    static void *AllocAutoHeap(const void *p, UPInt size, UPInt align, const AllocInfo &info) {
        return pGlobalHeap->AllocAutoHeap(p, size, align, &info);
    }

    static void *AllocInHeap(MemoryHeap *heap, UPInt size) { return heap->Alloc(size); }
    static void *AllocInHeap(MemoryHeap *heap, UPInt size, UPInt align) { return heap->Alloc(size, align); }
    static void *AllocInHeap(MemoryHeap *heap, UPInt size, const AllocInfo &info) { return heap->Alloc(size, &info); }
    static void *AllocInHeap(MemoryHeap *heap, UPInt size, UPInt align, const AllocInfo &info) {
        return heap->Alloc(size, align, &info);
    }

    static void *Realloc(void *p, UPInt newSize) { return pGlobalHeap->Realloc(p, newSize); }
    static void Free(void *p) { pGlobalHeap->Free(p); }
    static MemoryHeap *GetHeapByAddress(const void *p) { return pGlobalHeap->GetAllocHeap(p); }
    static bool DetectMemoryLeaks() { return pGlobalHeap->DumpMemoryLeaks(); }
};

// An address inside an object, to allocate in the heap of that object.
struct MemAddressStub { };

// Gives a class the operators new and delete of the Scaleform heaps. Only allocation next to an address counts under statId.
#define SF_MEMORY_REDEFINE_NEW(class_name, statId) \
    static void *operator new(Scaleform::UPInt sz) { return Scaleform::Memory::Alloc(sz); } \
    static void *operator new(Scaleform::UPInt sz, Scaleform::MemoryHeap *heap) { return Scaleform::Memory::AllocInHeap(heap, sz); } \
    static void *operator new(Scaleform::UPInt sz, Scaleform::MemoryHeap *heap, int) { return Scaleform::Memory::AllocInHeap(heap, sz); } \
    static void *operator new(Scaleform::UPInt sz, Scaleform::MemAddressStub *adr) { \
        return Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(statId, 0, 0)); \
    } \
    static void *operator new(Scaleform::UPInt sz, const char *, int) { return Scaleform::Memory::Alloc(sz); } \
    static void *operator new(Scaleform::UPInt sz, Scaleform::MemoryHeap *heap, const char *, int) { \
        return Scaleform::Memory::AllocInHeap(heap, sz); \
    } \
    static void *operator new(Scaleform::UPInt sz, Scaleform::MemAddressStub *adr, const char *, int) { \
        return Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(statId, 0, 0)); \
    } \
    static void *operator new(Scaleform::UPInt sz, int, const char *, int) { return Scaleform::Memory::Alloc(sz); } \
    static void *operator new(Scaleform::UPInt sz, Scaleform::MemoryHeap *heap, int, const char *, int) { \
        return Scaleform::Memory::AllocInHeap(heap, sz); \
    } \
    static void *operator new(Scaleform::UPInt sz, Scaleform::MemAddressStub *adr, int, const char *, int) { \
        return Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(statId, 0, 0)); \
    } \
    static void operator delete(void *p) { Scaleform::Memory::Free(p); } \
    static void operator delete(void *p, const char *, int) { Scaleform::Memory::Free(p); } \
    static void operator delete(void *p, int, const char *, int) { Scaleform::Memory::Free(p); } \
    static void operator delete(void *p, Scaleform::MemoryHeap *) { Scaleform::Memory::Free(p); } \
    static void operator delete(void *p, Scaleform::MemoryHeap *, int) { Scaleform::Memory::Free(p); } \
    static void operator delete(void *p, Scaleform::MemoryHeap *, const char *, int) { Scaleform::Memory::Free(p); } \
    static void operator delete(void *p, Scaleform::MemoryHeap *, int, const char *, int) { Scaleform::Memory::Free(p); } \
    static void operator delete(void *p, Scaleform::MemAddressStub *) { Scaleform::Memory::Free(p); } \
    static void operator delete(void *p, Scaleform::MemAddressStub *, int) { Scaleform::Memory::Free(p); } \
    static void operator delete(void *p, Scaleform::MemAddressStub *, const char *, int) { Scaleform::Memory::Free(p); } \
    static void operator delete(void *p, Scaleform::MemAddressStub *, int, const char *, int) { Scaleform::Memory::Free(p); }

// new in a given heap, or in the heap that holds an address.
#define SF_NEW new
#define SF_HEAP_NEW(pheap) new (pheap)
#define SF_HEAP_AUTO_NEW(addr) new ((Scaleform::MemAddressStub *)(addr))

// Base class for everything that is allocated in Scaleform's heaps.
template <int Stat>
class NewOverrideBase {
public:
    SF_MEMORY_REDEFINE_NEW(NewOverrideBase, Stat)
};

}  // namespace Scaleform
