#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "havok_base.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <atomic>

// @f4 0x1415d8530
// hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::DynamicTree::~DynamicTree
namespace f4m_1415d8540 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d8540)

struct hkMemoryAllocator_1415d8540 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1415d8540 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_1415d8540 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d8540*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415d8540<Elem_1415d8540>;
}   // namespace f4m_1415d8540
