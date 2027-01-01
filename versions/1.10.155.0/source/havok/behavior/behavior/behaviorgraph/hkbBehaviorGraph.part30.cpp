#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x1417471d0
// hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417471e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417471e0)

struct hkMemoryAllocator_1417471e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417471e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417471e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417471e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417471e0<Elem_1417471e0>;
}   // namespace f4m_1417471e0
