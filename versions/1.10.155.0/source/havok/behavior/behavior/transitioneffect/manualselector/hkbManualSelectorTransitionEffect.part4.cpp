#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "hkbContext.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141eeee20
// hkMemoryAllocator::_bufAlloc<hkbTransitionEffect *>   hkmemoryallocator.h:187
namespace f4m_141eeee30 {
struct Allocator_141eeee30 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc(Allocator_141eeee30* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141eeee30

// @f4 0x141eeef60
// hkArray<hkbTransitionEffect *,hkContainerHeapAllocator>::~hkArray<hkbTransitionEffect *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141eeef70 {
// src: PC_PDB_2019 0x140060630 (twin 0x141eeef70)

struct hkMemoryAllocator_141eeef70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141eeef70 {
    uint64_t f;
};

template <typename T>
struct hkArray_141eeef70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141eeef70*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141eeef70<Elem_141eeef70>;
}   // namespace f4m_141eeef70

// @f4 0x141eef050
// hkArray<hkbTransitionEffect *,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141eef060 {
struct hkMemoryAllocator_141eef060 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray_141eef060 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141eef060& operator=(const hkArray_141eef060& a);
};

// src: PC_PDB_2019 0x141eef060
hkArray_141eef060& hkArray_141eef060::operator=(const hkArray_141eef060& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141eef060*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141eef060*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141eef060

// @f4 0x141eef180
// hkArrayBase<hkbTransitionEffect *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141eef190 {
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

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141eef190

// @f4 0x141eef1f0
// hkArrayBase<hkbTransitionEffect *>::clear   hkarray.inl:90
namespace f4m_141eef200 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace f4m_141eef200

// @f4 0x141eef200
// hkArray<hkbTransitionEffect *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141eef210 {
// src: PC_PDB_2019 0x140060630 (twin 0x141eef210)

struct hkMemoryAllocator_141eef210 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141eef210 {
    uint64_t f;
};

template <typename T>
struct hkArray_141eef210 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141eef210*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141eef210<Elem_141eef210>;
}   // namespace f4m_141eef210

// @f4 0x141eef290
// hkArrayBase<hkbTransitionEffect *>::copyFromArray   hkarray.inl:119
namespace f4m_141eef2a0 {
// src: PC_PDB_2019 0x141eef2a0

struct hkMemoryAllocator_141eef2a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141eef2a0 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141eef2a0* target_141eef2a0(hkArrayBase_141eef2a0* self, hkMemoryAllocator_141eef2a0& alloc, const hkArrayBase_141eef2a0& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141eef2a0
