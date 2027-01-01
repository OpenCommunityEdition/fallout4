#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140575800
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::ForEach<QuestInstanceDataCollectFunc>   bstarray.h:688
namespace f4m_140575810 {
struct Item;
struct Context;

uint32_t QuestInstanceDataCollectFunc_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = QuestInstanceDataCollectFunc_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140575810
