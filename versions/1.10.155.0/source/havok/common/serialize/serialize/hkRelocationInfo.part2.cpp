#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141934940
// hkRelocationInfo::~hkRelocationInfo   hkrelocationinfo.cpp:13
namespace f4m_141934950 {
// src: PC_PDB_2019 0x141934950

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator141934950 {
    virtual void dtor_0() {}
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter141934950 {
    char f00[0x58];
    hkMemoryAllocator141934950* m_heap; // 0x58
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <class Ops, class Alloc>
class hkCachedHashMap {
public:
    ~hkCachedHashMap();
};

template <class V, class Alloc>
class hkStorageStringMap {
public:
    void clear();
};

template <class T>
struct hkArray141934950 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray141934950() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator141934950*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

struct hkRelocElem16 { char d[16]; };
struct hkRelocElem32 { char d[32]; };
struct hkRelocElem8  { char d[8]; };

class hkRelocationInfo {
public:
    hkArray141934950<hkRelocElem8> m_a00;   // 0x00
    hkArray141934950<hkRelocElem32> m_a10;  // 0x10
    hkArray141934950<hkRelocElem16> m_a20;  // 0x20
    hkArray141934950<hkRelocElem16> m_a30;  // 0x30
    hkStorageStringMap<int, hkContainerHeapAllocator>* m_map; // 0x40

    ~hkRelocationInfo();
};

hkRelocationInfo::~hkRelocationInfo() {
    hkStorageStringMap<int, hkContainerHeapAllocator>* p = m_map;
    if (p) {
        p->clear();
        ((hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>*)p)->~hkCachedHashMap();
        hkMemoryRouter141934950* router = (hkMemoryRouter141934950*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(p, 0x18);
    }
}
}   // namespace f4m_141934950

