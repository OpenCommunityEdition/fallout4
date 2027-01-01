#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141747170
// hkArray<hkbBehaviorGraph::GlobalTransitionData *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141747180 {
// src: PC_PDB_2019 0x140060630 (twin 0x141747180)

struct hkMemoryAllocator_141747180 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141747180 {
    uint64_t f;
};

template <typename T>
struct hkArray_141747180 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141747180*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141747180<Elem_141747180>;
}   // namespace f4m_141747180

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

// @f4 0x141747290
// hkArray<hkbNode *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417472a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417472a0)

struct hkMemoryAllocator_1417472a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417472a0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417472a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417472a0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417472a0<Elem_1417472a0>;
}   // namespace f4m_1417472a0

// @f4 0x141747b60
// hkPointerMap<hkbGenerator *,int,hkContainerHeapAllocator>::hasKey   hkpointermap.h:179
namespace f4m_141747b70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey(void*, void*, void*);

void* hkPointerMap_hasKey(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (hkMapBase_findKey(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_141747b70
