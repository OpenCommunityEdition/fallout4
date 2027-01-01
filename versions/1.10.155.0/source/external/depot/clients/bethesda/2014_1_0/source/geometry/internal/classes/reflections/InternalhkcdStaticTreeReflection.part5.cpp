#include "f4_common.h"
#include <winsock2.h>
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141a603f0
// hkArrayBase<hkcdStaticTree::CodecRaw>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a60400 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141a60400)

struct hkMemoryAllocator_141a60400 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141a60400 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141a60400 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a60400& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141a60400<Elem_141a60400>;
}   // namespace f4m_141a60400

// @f4 0x141a60460
// hkArray<hkcdStaticTree::CodecRaw,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a60470 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a60470)

struct hkMemoryAllocator_141a60470 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a60470 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a60470 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a60470*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a60470<Elem_141a60470>;
}   // namespace f4m_141a60470
