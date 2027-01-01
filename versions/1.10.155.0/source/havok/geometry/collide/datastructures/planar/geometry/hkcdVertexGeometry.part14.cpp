#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include <algorithm>
#include <intrin.h>

// @f4 0x141fe68a0
// hkArray<hkKeyPair,hkContainerHeapAllocator>::~hkArray<hkKeyPair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141fe68b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe68b0)

struct hkMemoryAllocator_141fe68b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141fe68b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141fe68b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe68b0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe68b0<Elem_141fe68b0>;
}   // namespace f4m_141fe68b0

// @f4 0x141fe7530
// hkArrayBase<hkKeyPair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141fe7540 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_2(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141fe7540

// @f4 0x141fe8060
// hkArray<hkKeyPair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141fe8070 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe8070)

struct hkMemoryAllocator_141fe8070 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141fe8070 {
    uint64_t f;
};

template <typename T>
struct hkArray_141fe8070 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fe8070*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fe8070<Elem_141fe8070>;
}   // namespace f4m_141fe8070
