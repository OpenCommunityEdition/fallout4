#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include <windows.h>

// @f4 0x141fa65b0
// hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::~hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141fa65c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fa65c0)

struct hkMemoryAllocator_141fa65c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141fa65c0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141fa65c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fa65c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fa65c0<Elem_141fa65c0>;
}   // namespace f4m_141fa65c0

// @f4 0x141fa66d0
// hkArray<hkEnum<enum hkaPredictiveCompressedAnimation::StorageClass,int>,hkContainerHeapAllocator>::~hkArray<hkEnum<enum hkaPredictiveCompressedAnimation::StorageClass,int>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141fa66e0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141fa66e0

// @f4 0x141fa6b90
// hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141fa6ba0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fa6ba0)

struct hkMemoryAllocator_141fa6ba0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141fa6ba0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141fa6ba0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141fa6ba0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141fa6ba0<Elem_141fa6ba0>;
}   // namespace f4m_141fa6ba0

// @f4 0x141fa6cc0
// hkArrayBase<hkEnum<enum hkaPredictiveCompressedAnimation::StorageClass,int> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141fa6cd0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fa6cd0)

struct hkMemoryAllocator_141fa6cd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141fa6cd0 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_141fa6cd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141fa6cd0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141fa6cd0<Elem_141fa6cd0>;
}   // namespace f4m_141fa6cd0

// @f4 0x141fa70f0
// hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141fa7100 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fa7100)

struct hkMemoryAllocator_141fa7100 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141fa7100 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141fa7100 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fa7100*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fa7100<Elem_141fa7100>;
}   // namespace f4m_141fa7100

// @f4 0x141fa7210
// hkArray<hkEnum<enum hkaPredictiveCompressedAnimation::StorageClass,int>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141fa7220 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fa7220)

struct hkMemoryAllocator_141fa7220 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141fa7220 {
    uint32_t f;
};

template <typename T>
struct hkArray_141fa7220 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fa7220*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fa7220<Elem_141fa7220>;
}   // namespace f4m_141fa7220
