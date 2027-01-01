#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x1401a99f0
// BGSLoadGameBuffer::LoadFormID<TESBoundObject>   bgsloadgamebuffer.h:123
namespace f4m_1401a9a00 {
// src: RTTI
class TESBoundObject : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESBoundObject; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, TESBoundObject** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESBoundObject*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_1401a9a00

// @f4 0x1401aa380
// BSTArray<BGSEquipSlot const *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1401aa390 {
// The scrap-backed allocator of the array.  src: reasoned name
class BSScrapArrayAllocator
{
public:
    void* m_pHeap;        // 0x00
    void* m_pData;        // 0x08
    uint32_t m_uCapacity; // 0x10
};

// The array: scrap allocator followed by the element count.  src: reasoned name
struct PointerArray
{
    BSScrapArrayAllocator m_kAllocator;  // 0x00
    BSTArrayBase m_kBase;         // 0x18
};

// src: reasoned name — appends a pointer to the array.
uint32_t BSTArray_Add_2(PointerArray* self, void** value)
{
    uint32_t capacity = self->m_kAllocator.m_uCapacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&self->m_kAllocator);

    uint32_t index = self->m_kBase.AddUninitialized(functor, capacity, sizeof(void*));

    void** element = (void**)((uint8_t*)self->m_kAllocator.m_pData + (size_t)index * sizeof(void*));
    if (element)
        *element = *value;

    return index;
}
}   // namespace f4m_1401aa390

// @f4 0x1401aa420
// BSTArray<BGSEquipSlot const *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401aa430 {
struct BGSEquipSlot;  // BGSEquipSlot
class ScrapHeap;

// BSTArray<BGSEquipSlot*, BSScrapArrayAllocator>
struct BGSEquipSlotPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSEquipSlotPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSEquipSlot*));
}
}   // namespace f4m_1401aa430

// @f4 0x1401aa4d0
// BGSInventoryEquipSlots::GetSlotCount   bgsinventoryequipslots.h:53
namespace f4m_1401aa4e0 {
extern "C" uint32_t BGSInventoryEquipSlots_GetSlotCount(uint32_t* self)
{
    uint32_t val = *self;
    uint32_t rax = 0;

    if (val != 0)
    {
        do {
            val &= (val - 1);
            rax++;
        } while (val != 0);
    }

    return rax;
}
}   // namespace f4m_1401aa4e0
