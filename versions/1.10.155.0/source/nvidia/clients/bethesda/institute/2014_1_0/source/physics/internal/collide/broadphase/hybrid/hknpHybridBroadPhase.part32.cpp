#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x14179bf90
// hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14179bfa0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179bfa0)

struct hkMemoryAllocator_14179bfa0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14179bfa0 {
    uint64_t f;
};

template <typename T>
struct hkArray_14179bfa0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179bfa0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179bfa0<Elem_14179bfa0>;
}   // namespace f4m_14179bfa0
