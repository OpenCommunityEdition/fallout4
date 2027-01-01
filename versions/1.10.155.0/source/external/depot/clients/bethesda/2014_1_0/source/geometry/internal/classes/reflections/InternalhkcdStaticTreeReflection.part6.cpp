#include "f4_common.h"
#include <cstdint>
#include <windows.h>

// @f4 0x141a5fd00
// hkArray<hkcdStaticTree::CodecRaw,hkContainerHeapAllocator>::~hkArray<hkcdStaticTree::CodecRaw,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a5fd10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fd10)

struct hkMemoryAllocator_141a5fd10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5fd10 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5fd10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5fd10*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5fd10<Elem_141a5fd10>;
}   // namespace f4m_141a5fd10
