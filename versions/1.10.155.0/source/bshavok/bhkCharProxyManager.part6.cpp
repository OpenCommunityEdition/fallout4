#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "hkPlanarPrelude.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x141dd3030
// BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:43
namespace f4m_141dd3040 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141dd3040

// @f4 0x141dd3050
// BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<1   bstarray.inl:43
namespace f4m_141dd3060 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd3060

// @f4 0x141dd3070
// BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:43
namespace f4m_141dd3080 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd3080

// @f4 0x141dd3090
// BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>   bstarray.inl:43
namespace f4m_141dd30a0 {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141dd30a0

// @f4 0x141dd3160
// bhkCharProxyManager::ThreadLocalCharRBDeferredCmds::ThreadLocalCharRBDeferredCmds
namespace f4m_141dd3170 {
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
};

void BSTAlignedHeapArrayAllocatorBase_ctor(BSScrapArrayAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ScrapArray {
    __forceinline void Construct() {
        BSTAlignedHeapArrayAllocatorBase_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ScrapArraySet {
    ScrapArraySet* bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_ctor();

    ScrapArray arrays[4];
};

// Constructs the four scrap arrays in place.
ScrapArraySet* ScrapArraySet::bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_ctor() {
    arrays[0].Construct();
    arrays[1].Construct();
    arrays[2].Construct();
    arrays[3].Construct();
    return this;
}
}   // namespace f4m_141dd3170

// @f4 0x141dd3440
// BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141dd3450 {
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* alloc);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

namespace bst_cdi_141dd3450 {
struct SubArr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    __forceinline SubArr() {
        BSTAlignedHeapArrayAllocatorBase_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};
struct Elem {
    SubArr a0;
    SubArr a1;
    SubArr a2;
    SubArr a3;
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi_141dd3450

extern "C" void BSTArray_ConstructDefaultItems(bst_cdi_141dd3450::Arr* self, uint32_t startIdx, uint32_t count) {
    using namespace bst_cdi_141dd3450;
    Elem* p = static_cast<Elem*>(self->alloc.data) + startIdx;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace f4m_141dd3450

// @f4 0x141dd3ca0
// BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds,BSTAlignedHeapArrayAllocator<16>::Allocator>::SetSize   bstarray.inl:380
namespace f4m_141dd3cb0 {
struct Item60;
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(Item60* item);

struct Item60 {
    __forceinline ~Item60() {
        bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(this);
    }

    uint8_t unk00[0x60];
};

struct ItemArray;
bool BSTAlignedHeapArrayAllocatorBase_Allocate(ItemArray* array, uint8_t alignment, uint32_t count, uint32_t itemSize);
bool BSTAlignedHeapArrayAllocatorBase_Reallocate(ItemArray* array, uint8_t alignment, uint32_t count, uint32_t oldCount, uint32_t frontCount, uint32_t shiftCount, uint32_t itemSize);
void BSTArray_DestructItems(ItemArray* array, uint32_t index, uint32_t count);
void BSTArray_ConstructDefaultItems(ItemArray* array, uint32_t index, uint32_t count);

struct ItemArray {
    bool BSTArray_SetSize(uint32_t newSize);

    __forceinline void Clear() {
        Item60* items = data;
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~Item60();
            }
            size = 0;
        }
    }

    Item60* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
};

// Resizes the array, constructing or destroying items as needed.
bool ItemArray::BSTArray_SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTAlignedHeapArrayAllocatorBase_Allocate(this, 0x10, newSize, sizeof(Item60));
        } else {
            ok = BSTAlignedHeapArrayAllocatorBase_Reallocate(this, 0x10, newSize, size, 0, 0, sizeof(Item60));
        }
        if (!ok) {
            goto done;
        }
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    } else if (newSize < size) {
        BSTArray_DestructItems(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    }
    size = newSize;
done:
    return ok;
}
}   // namespace f4m_141dd3cb0
