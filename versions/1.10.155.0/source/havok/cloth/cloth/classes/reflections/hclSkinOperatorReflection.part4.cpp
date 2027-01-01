#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e015f0
// hkArray<hclSkinOperator::BoneInfluence,hkContainerHeapAllocator>::~hkArray<hclSkinOperator::BoneInfluence,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e01600 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e01600

// @f4 0x141e01720
// hkArrayBase<hclSkinOperator::BoneInfluence>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e01730 {
typedef unsigned short Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, unsigned);
};
struct Array {
    Element* data;
    int count;
    unsigned capacity;
    void hkArrayBase_clearAndDeallocate(Allocator* allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator* allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator->ReturnMemory(data, (capacity & 0x3fffffff) * 2);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141e01730

// @f4 0x141e01790
// hkArray<hclSkinOperator::BoneInfluence,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e017a0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141e017a0
