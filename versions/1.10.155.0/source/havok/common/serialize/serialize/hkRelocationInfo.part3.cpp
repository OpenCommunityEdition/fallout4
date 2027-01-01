#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141934cd0
// hkStorageStringMap<int,hkContainerHeapAllocator>::`scalar deleting destructor'
namespace f4m_141934ce0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

struct hkContainerHeapAllocator {};
struct hkStringMapOperations {};

template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    ~hkCachedHashMap() throw();
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_extra;
};

template <class V, class Allocator>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Allocator>
{
};

template <class V, class Allocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
public:
    ~hkStorageStringMap() throw() { clear(); }
    void clear();

    void operator delete(void* p, size_t nbytes)
    {
        if (p)
            hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    void* hkStorageStringMap_scalar_deleting_destructor(uint32_t flags);
};

template <class V, class Allocator>
void* hkStorageStringMap<V, Allocator>::hkStorageStringMap_scalar_deleting_destructor(uint32_t flags)
{
    this->~hkStorageStringMap();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}

// src: PC_PDB_2019 0x141934ce0
template void* hkStorageStringMap<int, hkContainerHeapAllocator>::hkStorageStringMap_scalar_deleting_destructor(uint32_t);
}   // namespace f4m_141934ce0
