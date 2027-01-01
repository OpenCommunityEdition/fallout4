#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417fb7a0
// hkDefaultClassNameRegistrycreate   hkdefaultclassnameregistry.cpp:12
namespace f4m_1417fb7b0 {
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
    hkCachedHashMap(Ops ops) throw();
    char m_storage[0x18];
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkReferencedObject() throw() : m_memSizeAndRefCount(0xffff0001) {}
    uint32_t m_memSizeAndRefCount;
};

class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual ~hkClassNameRegistry();
};

class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    hkDynamicClassNameRegistry() throw() : m_version("hk_2014.1.0-r1"), m_map(hkStringMapOperations()) {}
    virtual ~hkDynamicClassNameRegistry();

    const char* m_version;              // 0x10
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;   // 0x18
};

class hkDefaultClassNameRegistry : public hkDynamicClassNameRegistry
{
public:
    hkDefaultClassNameRegistry() throw() {}
    virtual ~hkDefaultClassNameRegistry();

    static void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0x38);
    }
};

// src: PC_PDB_2019 0x1417fb7b0
hkDefaultClassNameRegistry* hkDefaultClassNameRegistrycreate()
{
    return new hkDefaultClassNameRegistry;
}
}   // namespace f4m_1417fb7b0

// @f4 0x142ae1ec0
// `dynamic initializer for 'hkSingletonRegisterhkDefaultClassNameRegistry''   hkdefaultclassnameregistry.cpp:12
namespace f4m_142ae1ed0 {
extern "C" {
    extern void* hkSingletonInitList_f;
    extern void* DAT_143830d38;
    extern float hkSingletonRegisterhkDefaultClassNameRegistry_f;
}

void init_hkSingletonRegisterhkDefaultClassNameRegistry() {
    void* temp = hkSingletonInitList_f;
    DAT_143830d38 = temp;
    hkSingletonInitList_f = (void*)&hkSingletonRegisterhkDefaultClassNameRegistry_f;
}
}   // namespace f4m_142ae1ed0
