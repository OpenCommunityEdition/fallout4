#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <new>
#include <cstdint>

// @f4 0x140e17410
// Find<SpellItem *,ArrayEqualFunctor<SpellItem *,SpellItem *>,BSTSmallArrayHeapAllocator<8>,SpellItem *>   bstarrayalg.h:197
namespace f4m_140e17420 {
uint32_t Find_4(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 16);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_140e17420

// @f4 0x140e17470
// Find<SpellItem *,BSTSmallArrayHeapAllocator<8>,SpellItem *>   bstarrayalg.h:220
namespace f4m_140e17480 {
typedef uint64_t _Elem_140e17480;
struct _SmallArr_140e17480 {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        _Elem_140e17480 inlineBuf[1];
        _Elem_140e17480* heapPtr;
    };
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            _Elem_140e17480* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey_140e17480(_SmallArr_140e17480* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace f4m_140e17480

// @f4 0x140e1a460
// BSTArray<SpellItem *,BSTSmallArrayHeapAllocator<8> >::MoveItems   bstarray.inl:1478
namespace f4m_140e1a470 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8_140e1a470(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_140e1a470

// @f4 0x140e1b300
// BSTArray<SpellItem *,BSTSmallArrayHeapAllocator<8> >::RemoveFast   bstarray.inl:1146
namespace f4m_140e1b310 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize8_140e1b310(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x8);
    entries->size -= count;
}
}   // namespace f4m_140e1b310
