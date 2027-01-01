#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140238200
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<16> >::~BSTArray<unsigned int,BSTSmallArrayHeapAllocator<16> >   bstarray.inl:155
namespace f4m_140238210 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140238210 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140238210 {
    void BSTArray_dtor();

    SmallArrayAllocator_140238210 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140238210::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140238210

// @f4 0x140238440
// BSTArray<BSTEventSink<PickRefUpdateEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PickRefUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238450 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPickRefUpdateEventPtrArray::BSTArray_dtor_10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238450

// @f4 0x140238660
// BSTArray<hknpShape *,BSTArrayHeapAllocator>::~BSTArray<hknpShape *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140238670 {
struct HknpShape;  // hknpShape
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<hknpShape*, BSTArrayHeapAllocator>
struct HknpShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_19();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HknpShapePtrArray::BSTArray_dtor_19()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140238670

// @f4 0x1402388e0
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHea   bstarray.inl:155
namespace f4m_1402388f0 {
struct SharedEntry;
struct ArraySize
{
    uint32_t count;
};

struct EntryArray
{
    SharedEntry** entries;
    uint32_t capacity;
    uint32_t capacityFlags;
    ArraySize size;
};

void BSTArray_Clear(EntryArray* array, bool releaseStorage);
void BSTArrayBase_dtor(ArraySize* size);
void BSTArrayHeapAllocator_dtor(EntryArray* array);

void BSTArray_dtor_29(EntryArray* array)
{
    BSTArray_Clear(array, true);
    BSTArrayBase_dtor(&array->size);
    return BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_1402388f0
