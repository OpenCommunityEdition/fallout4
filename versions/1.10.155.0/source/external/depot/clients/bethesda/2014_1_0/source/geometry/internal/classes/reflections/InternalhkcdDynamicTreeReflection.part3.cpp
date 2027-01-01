#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x141a5ed80
// hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecInt16>::~DefaultDynamicStorage<hkcdDynamicTree::CodecInt16>
namespace f4m_141a5ed90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ed90)

struct hkMemoryAllocator_141a5ed90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5ed90 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5ed90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5ed90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5ed90<Elem_141a5ed90>;
}   // namespace f4m_141a5ed90

// @f4 0x141a5ede0
// hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecInt16>::~DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecInt16>
namespace f4m_141a5edf0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5edf0)

struct hkMemoryAllocator_141a5edf0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5edf0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5edf0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5edf0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5edf0<Elem_141a5edf0>;
}   // namespace f4m_141a5edf0

// @f4 0x141a5eea0
// hkArray<hkcdDynamicTree::CodecInt16,hkContainerHeapAllocator>::~hkArray<hkcdDynamicTree::CodecInt16,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a5eeb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5eeb0)

struct hkMemoryAllocator_141a5eeb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5eeb0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5eeb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5eeb0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5eeb0<Elem_141a5eeb0>;
}   // namespace f4m_141a5eeb0

// @f4 0x141a5f030
// hkcdDynamicTree::DynamicStorageInt16::~DynamicStorageInt16
namespace f4m_141a5f040 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f040)

struct hkMemoryAllocator_141a5f040 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5f040 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5f040 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5f040*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5f040<Elem_141a5f040>;
}   // namespace f4m_141a5f040

// @f4 0x141a5f650
// hkArrayBase<hkcdDynamicTree::CodecInt16>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a5f660 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141a5f660)

struct hkMemoryAllocator_141a5f660 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141a5f660 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141a5f660 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a5f660& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141a5f660<Elem_141a5f660>;
}   // namespace f4m_141a5f660

// @f4 0x141a5f6c0
// hkArray<hkcdDynamicTree::CodecInt16,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a5f6d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f6d0)

struct hkMemoryAllocator_141a5f6d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141a5f6d0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141a5f6d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a5f6d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a5f6d0<Elem_141a5f6d0>;
}   // namespace f4m_141a5f6d0
