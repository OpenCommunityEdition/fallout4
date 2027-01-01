#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <Windows.h>
#include "BSSpinLock.h"

// @f4 0x140109060
// BSTArray<BSTEventSink<CellAttachDetachEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140109070 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSTEventSinkCellAttachDetachEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCellAttachDetachEventPtrArray::BSTArray_Add(BSTEventSinkCellAttachDetachEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCellAttachDetachEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCellAttachDetachEvent**>(data)[index]) BSTEventSinkCellAttachDetachEvent*(item);
    }
    return index;
}
}   // namespace f4m_140109070

// @f4 0x140109120
// BSTArray<TESObjectCELL *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140109130 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_3(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140109130

// @f4 0x140109320
// BSTArray<BSTEventSink<CellAttachDetachEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140109330 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCellAttachDetachEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCellAttachDetachEvent*));
}
}   // namespace f4m_140109330

// @f4 0x1401093a0
// BSTArray<TESObjectCELL *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401093b0 {
struct TESObjectCELL;  // TESObjectCELL
class ScrapHeap;

// BSTArray<TESObjectCELL*, BSScrapArrayAllocator>
struct TESObjectCELLPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectCELLPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL*));
}
}   // namespace f4m_1401093b0

// @f4 0x1401095c0
// BSTArray<TESObjectCELL *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401095d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1401095d0

// @f4 0x1401095f0
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140109600 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectCELLPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140109600

// @f4 0x140109a60
// BSTArray<TESObjectCELL *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140109a70 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140109a70

// @f4 0x140109a70
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140109a80 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_140109a80
