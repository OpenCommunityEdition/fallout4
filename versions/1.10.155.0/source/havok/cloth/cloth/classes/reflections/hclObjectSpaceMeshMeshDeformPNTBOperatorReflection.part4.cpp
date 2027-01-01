#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141dfdcc0
// hkArray<hclObjectSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfdcd0 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdcd0

// @f4 0x141dfdd20
// hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>::~hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141dfdd30 {
class hkMemoryAllocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void bufFree(void* memory, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The container heap allocator.  src: modding community (hkContainerHeapAllocator::s_alloc)
inline hkMemoryAllocator& ContainerAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct Block1K {
    uint8_t bytes[0x400];
};

// A Havok-style array.  src: modding community (hkArray)
struct Block1KArray {
    Block1K* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not owned.
void hkArray_dtor_2(Block1KArray* array) {
    array->size = 0;
    if ((array->capacityAndFlags & 0x80000000) == 0) {
        ContainerAllocator().bufFree(array->data, (array->capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(Block1K)));
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdd30

// @f4 0x141dfde60
// hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfde70 {
// Memory allocator interface; slot 4 frees a buffer of a given size.
class BufferAllocator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void FreeBuffer(void* buffer, int size);
};

// A 0x200-byte element.
struct LargeElement
{
    uint8_t data[0x200];
};

// Dynamic array; bit 31 of the capacity word marks storage it does not own.
struct LargeElementArray
{
    LargeElement* data;
    int size;              // 0x08
    int capacityAndFlags;  // 0x0c

    void hkArrayBase_clearAndDeallocate(BufferAllocator* allocator);
};

// Empties the array and releases its storage when owned, leaving it with no buffer.
void LargeElementArray::hkArrayBase_clearAndDeallocate(BufferAllocator* allocator)
{
    size = 0;
    if ((capacityAndFlags & 0x80000000) == 0)
        allocator->FreeBuffer(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(LargeElement));
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfde70

// @f4 0x141dfdec0
// hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141dfded0 {
class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct Element_141dfded0
{
    char bytes[1024];
};

struct hkArray_141dfded0
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArrayBase_clearAndDeallocate_2(hkDataAllocator& alloc);

    Element_141dfded0* m_data;          // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

void hkArray_141dfded0::hkArrayBase_clearAndDeallocate_2(hkDataAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element_141dfded0));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141dfded0

// @f4 0x141dfdf40
// hkArray<hclObjectSpaceDeformer::LocalBlockPNTB,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfdf50 {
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
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 512);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdf50

// @f4 0x141dfdfa0
// hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141dfdfb0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Elem_141dfdfb0 { char data[1024]; };

struct Arr_141dfdfb0
{
    Elem_141dfdfb0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArray_clearAndDeallocate_2();
};

void Arr_141dfdfb0::hkArray_clearAndDeallocate_2()
{
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Elem_141dfdfb0));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141dfdfb0
