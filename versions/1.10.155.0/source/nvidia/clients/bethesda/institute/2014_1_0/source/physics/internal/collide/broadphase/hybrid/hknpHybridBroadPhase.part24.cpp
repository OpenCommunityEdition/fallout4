#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x14179bff0
// hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14179c000 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c000)

struct hkMemoryAllocator_14179c000 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14179c000 {
    uint64_t f;
};

template <typename T>
struct hkArray_14179c000 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c000*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c000<Elem_14179c000>;
}   // namespace f4m_14179c000

// @f4 0x14179c050
// hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14179c060 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c060)

struct hkMemoryAllocator_14179c060 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_14179c060 {
    uint64_t f;
};

template <typename T>
struct hkArray_14179c060 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c060*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c060<Elem_14179c060>;
}   // namespace f4m_14179c060

// @f4 0x14179c1d0
// hkArray<hkRadixSort::SortData32,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14179c1e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c1e0)

struct hkMemoryAllocator_14179c1e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14179c1e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_14179c1e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c1e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c1e0<Elem_14179c1e0>;
}   // namespace f4m_14179c1e0
