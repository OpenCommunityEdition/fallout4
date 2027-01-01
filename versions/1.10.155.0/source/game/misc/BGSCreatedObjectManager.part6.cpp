#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "Setting.h"
#include <stdint.h>
#include <cstdint>

// @f4 0x140d170c0
// BSTArray<EffectItem,BSTArrayHeapAllocator>::BSTArray<EffectItem,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d170d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d170d0

// @f4 0x140d173d0
// BSTArray<EffectItem,BSTArrayHeapAllocator>::~BSTArray<EffectItem,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d173e0 {
extern void EffectItem_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_2(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                EffectItem_dtor(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140d173e0

// @f4 0x140d17d40
// BSTArray<EffectItem,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d17d50 {
extern "C" void EffectItem_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                EffectItem_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140d17d50

// @f4 0x140d17e10
// BSTArray<EffectItem,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140d17e20 {
// EffectItem (40 bytes)
struct EffectItem {
    // EffectItem::EffectItem  // src: modding community (Buffout 4 PDB)
    void EffectItem_ctor_2();

    uint8_t bytes[40];
};

// BSTArray<EffectItem, BSTArrayHeapAllocator>
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void EffectItemArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    EffectItem* item = &static_cast<EffectItem*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->EffectItem_ctor_2();
        }
        ++item;
    }
}
}   // namespace f4m_140d17e20

// @f4 0x140d17f50
// BSTArray<EffectItem,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140d17f60 {
// EffectItem (40 bytes)
struct EffectItem {
    // EffectItem::~EffectItem  // src: modding community (Buffout 4 PDB)
    void EffectItem_dtor();

    uint8_t bytes[40];
};

// BSTArray<EffectItem, BSTArrayHeapAllocator>
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void EffectItemArray::DestructItems(uint32_t start, uint32_t count)
{
    EffectItem* item = &static_cast<EffectItem*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->EffectItem_dtor();
        ++item;
    }
}
}   // namespace f4m_140d17f60

// @f4 0x140d183b0
// BSTArray<EffectItem,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140d183c0 {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem, BSTArrayHeapAllocator>
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EffectItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(EffectItem) */);
}
}   // namespace f4m_140d183c0

// @f4 0x140d18720
// BSTArray<EffectItem,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140d18730 {
// BSTArray_Remove: removes `count` elements starting at `index` from an array of
// DualBufferContext.  This unit only needs the element size, not its fields.

struct DualBufferContext {
    uint8_t bytes[0x28];
};

void DestroyDualBufferContext(DualBufferContext* context);

struct DualBufferContextArray : BSTArrayHeapAllocator, BSTArrayBase {
};

void BSTArray_Remove(DualBufferContextArray* array, uint32_t index, uint32_t count)
{
    if (count == array->size) {
        if (array->data) {
            DualBufferContext* item = static_cast<DualBufferContext*>(array->data);
            uint32_t n = array->size;
            for (uint32_t i = 0; i < n; ++i) {
                DestroyDualBufferContext(&item[i]);
            }
            array->size = 0;
        }
    } else {
        DualBufferContext* item = static_cast<DualBufferContext*>(array->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            DestroyDualBufferContext(&item[i]);
        }
        array->MoveItems(array->data, index, index + count, array->size - index - count,
                         sizeof(DualBufferContext));
        array->size -= count;
    }
}
}   // namespace f4m_140d18730

// @f4 0x140d18e50
// BSTArray<EffectItem,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140d18e60 {
// src: PC_PDB_2019 0x140d18e60

class EffectItem
{
public:
    uint8_t aucData[0x28];
};

void EffectItem_dtor(EffectItem* apItem);
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount, uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

template <class T, class Allocator>
class BSTArray;

void BSTArray_ConstructDefaultItems(BSTArray<EffectItem, BSTArrayHeapAllocator>* apArray, uint32_t auiStart, uint32_t auiCount);
void BSTArray_DestructItems(BSTArray<EffectItem, BSTArrayHeapAllocator>* apArray, uint32_t auiStart, uint32_t auiCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);
};

template <>
bool BSTArray<EffectItem, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        EffectItem* items = static_cast<EffectItem*>(data);
        if (items)
        {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                EffectItem_dtor(&items[i]);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else if (aiNewSize > capacity)
    {
        if (capacity == 0)
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(EffectItem));
        else
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(EffectItem));
        if (bResult)
            BSTArray_ConstructDefaultItems(this, size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        BSTArray_DestructItems(this, aiNewSize, size - aiNewSize);
    }
    else
    {
        BSTArray_ConstructDefaultItems(this, size, aiNewSize - size);
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_140d18e60
