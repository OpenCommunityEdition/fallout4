#include "f4_common.h"


// @f4 0x141dfe5c0
// hkArray<hclObjectSpaceDeformer::LocalBlockP,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::LocalBlockP,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfe5d0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfe5d0

// @f4 0x141dfe620
// hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfe630 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_2(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfe630

// @f4 0x141dfe760
// hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfe770 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfe770

// @f4 0x141dfe7c0
// hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfe7d0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArrayBase_clearAndDeallocate_2(hkArray48* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 256);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfe7d0

// @f4 0x141dfe840
// hkArray<hclObjectSpaceDeformer::LocalBlockP,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfe850 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfe850

// @f4 0x141dfe8a0
// hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfe8b0 {
struct HavokAllocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void FreeBlock(void* memory, uint32_t bytes);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

inline void ReleaseBlock(void* memory, uint32_t bytes)
{
    HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->FreeBlock(memory, bytes);
}

struct HavokArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArray_clearAndDeallocate_2(HavokArray* array)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        const uint32_t capacity = capacityAndFlags & 0x3fffffffu;
        ReleaseBlock(array->data, capacity * 256);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141dfe8b0
