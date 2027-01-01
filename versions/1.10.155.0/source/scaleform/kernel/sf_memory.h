#pragma once

namespace Scaleform { class MemoryHeap; class SysAllocPaged; struct AllocInfo; struct MemAddressStub; }

namespace Scaleform {

class Memory {
public:
    static void SetGlobalHeap(Scaleform::MemoryHeap *);
    static Scaleform::MemoryHeap * GetGlobalHeap();
    static void CreateArena(unsigned __int64, Scaleform::SysAllocPaged *);
    static void DestroyArena(unsigned __int64);
    static bool ArenaIsEmpty(unsigned __int64);
    static void * Alloc(unsigned __int64, unsigned __int64, const Scaleform::AllocInfo &);
    static void * Alloc(unsigned __int64, const Scaleform::AllocInfo &);
    static void * Alloc(unsigned __int64, unsigned __int64);
    static void * Alloc(unsigned __int64 size);
    static void * AllocAutoHeap(const void *, unsigned __int64, unsigned __int64, const Scaleform::AllocInfo &);
    static void * AllocAutoHeap(const void * p, unsigned __int64 size, const Scaleform::AllocInfo & info);
    static void * AllocAutoHeap(const void * p, unsigned __int64 size, unsigned __int64 info);
    static void * AllocAutoHeap(const void *, unsigned __int64);
    static void * AllocInHeap(Scaleform::MemoryHeap *, unsigned __int64, unsigned __int64, const Scaleform::AllocInfo &);
    static void * AllocInHeap(Scaleform::MemoryHeap *, unsigned __int64, const Scaleform::AllocInfo &);
    static void * AllocInHeap(Scaleform::MemoryHeap *, unsigned __int64, unsigned __int64);
    static void * AllocInHeap(Scaleform::MemoryHeap *, unsigned __int64);
    static void * Realloc(void *, unsigned __int64);
    static void Free(void * p);
    static Scaleform::MemoryHeap * GetHeapByAddress(const void *);
    static bool DetectMemoryLeaks();
    static Scaleform::MemoryHeap * pGlobalHeap;
};

struct MemAddressStub {
};

template <int T>
class NewOverrideBase {
public:
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int, const char *, int);
    static void * operator new(unsigned __int64, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, const char *, int);
    static void * operator new(unsigned __int64, const char *, int);
    static void * operator new(unsigned __int64 sz, Scaleform::MemAddressStub * adr);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
    static void * operator new(unsigned __int64 sz, Scaleform::MemoryHeap * adr);
    static void * operator new(unsigned __int64 sz);
    static void operator delete(void *, Scaleform::MemAddressStub *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *);
    static void operator delete(void *, Scaleform::MemoryHeap *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *);
    static void operator delete(void *, int, const char *, int);
    static void operator delete(void *, const char *, int);
    static void operator delete(void * p);
};

}  // namespace Scaleform
