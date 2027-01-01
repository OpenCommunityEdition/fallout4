#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x14080b830
// hkArrayUtil::constructWithCopy<BGSGamebryoSequenceTrigger>   hkarrayutil.inl:33
namespace f4m_14080b840 {
// src: reasoned name. What each item is built from.
struct ItemSource18;

void BGSGamebryoSequenceTrigger_ctor(void* item, const ItemSource18* source) throw();  // the item's constructor

// src: reasoned name. One 0x18-byte item built from a source.
struct BuiltItem18 {
    explicit BuiltItem18(const ItemSource18* source) { BGSGamebryoSequenceTrigger_ctor(this, source); }

    char unk[0x18];
};

// src: reasoned name (one instance of an uninitialized-fill template). Constructs count items in place from the source.
void hkArrayUtil_constructWithCopy(BuiltItem18* items, int32_t count, const ItemSource18* source)
{
    if (count > 0) {
        BuiltItem18* item = items;
        uint64_t left = static_cast<uint32_t>(count);
        do {
            new (item) BuiltItem18(source);
            ++item;
        } while (--left);
    }
}
}   // namespace f4m_14080b840

// @f4 0x14080bd10
// hkArray<BGSGamebryoSequenceTrigger,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_14080bd20 {
// src: reasoned name. What each item is built from.
struct ItemSource18;

void BGSGamebryoSequenceTrigger_ctor(void* item, const ItemSource18* source) throw();  // the item's constructor

// src: reasoned name. One 0x18-byte item built from a source.
struct BuiltItem18 {
    explicit BuiltItem18(const ItemSource18* source) { BGSGamebryoSequenceTrigger_ctor(this, source); }

    char unk[0x18];
};

// src: reasoned name. A growable array of built items: the block, the count and the capacity (top two bits are
// flags).
struct BuiltItemArray {
    BuiltItem18* items;         // 00
    int32_t count;              // 08
    uint32_t capacityAndFlags;  // 0C
};

struct ArrayHeapGlobal;
extern ArrayHeapGlobal hkContainerHeapAllocator_s_alloc;  // the heap the array grows on

void hkArrayUtil_reserveMore(ArrayHeapGlobal* heap, BuiltItemArray* array, uint32_t itemSize);  // grows the array

// src: reasoned name (push_back, one instance of the template). Grows the array when full, builds the new item from
// the source and counts it.
void hkArray_pushBack(BuiltItemArray* array, const ItemSource18* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(BuiltItem18));
    }
    new (&array->items[array->count]) BuiltItem18(source);
    ++array->count;
}
}   // namespace f4m_14080bd20
