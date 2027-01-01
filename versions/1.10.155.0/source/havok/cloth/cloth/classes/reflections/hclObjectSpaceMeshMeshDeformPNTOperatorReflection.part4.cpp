#include "f4_common.h"
#include <stdint.h>

// @f4 0x141dfe150
// hkArray<hclObjectSpaceDeformer::LocalBlockPNT,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::LocalBlockPNT,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfe160 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 384);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfe160

// @f4 0x141dfe1b0
// hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNT,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNT,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfe1c0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 768);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfe1c0

// @f4 0x141dfe2f0
// hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNT>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfe300 {
class FUN_141dfe300_Allocator {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Free(void* block, uint32_t size);
};

struct FUN_141dfe300_Buffer {
    void* data;
    uint32_t used;
    int32_t capacity;
};

// Releases the buffer's storage when it is heap-owned and resets it to the empty state.
void hkArrayBase_clearAndDeallocate(FUN_141dfe300_Buffer* buffer, FUN_141dfe300_Allocator* allocator)
{
    buffer->used = 0;
    if (buffer->capacity >= 0) {
        allocator->Free(buffer->data, (buffer->capacity & 0x3fffffff) * 0x180);
    }
    buffer->data = 0;
    buffer->capacity = 0x80000000;
}
}   // namespace f4m_141dfe300

// @f4 0x141dfe340
// hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfe350 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// class key unknown (no RTTI)
class hclObjectSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct LocalBlockUnpackedPNT {
        uint8_t data[0x300];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclObjectSpaceDeformer::LocalBlockUnpackedPNT)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dfe350

// @f4 0x141dfe3b0
// hkArray<hclObjectSpaceDeformer::LocalBlockPNT,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfe3c0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 384);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfe3c0

// @f4 0x141dfe410
// hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNT,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfe420 {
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

void hkArray_clearAndDeallocate_2(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 768);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfe420
