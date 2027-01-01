#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x1417fb810
// hkTypeInfoRegistrycreate   hktypeinforegistry.cpp:12
namespace f4m_1417fb820 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
    char m_storage[0x18];
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    uint32_t m_memSizeAndRefCount;
};

// src: RTTI
class hkTypeInfoRegistry : public hkReferencedObject
{
public:
    hkTypeInfoRegistry() : m_map(hkStringMapOperations()), m_a(1), m_b(1) {}
    virtual ~hkTypeInfoRegistry();

    static void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0x30);
    }

    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;   // 0x10
    int m_a;                                                                  // 0x28
    int m_b;                                                                  // 0x2c
};

// src: PC_PDB_2019 0x1417fb820
hkTypeInfoRegistry* hkTypeInfoRegistrycreate_f()
{
    return new hkTypeInfoRegistry;
}
}   // namespace f4m_1417fb820

// @f4 0x142ae1ee0
// `dynamic initializer for 'hkSingletonRegisterhkTypeInfoRegistry''   hktypeinforegistry.cpp:12
namespace f4m_142ae1ef0 {
extern "C" {
    extern void* hkSingletonInitList_f;
    extern void* DAT_143830d58;
    extern float hkSingletonRegisterhkTypeInfoRegistry_f;
}

void init_hkSingletonRegisterhkTypeInfoRegistry() {
    void* temp = hkSingletonInitList_f;
    DAT_143830d58 = temp;
    hkSingletonInitList_f = (void*)&hkSingletonRegisterhkTypeInfoRegistry_f;
}
}   // namespace f4m_142ae1ef0
