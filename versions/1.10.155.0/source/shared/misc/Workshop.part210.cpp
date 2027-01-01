#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x140228fd0
// IsInArray<BSTEventSink<PickRefUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent> *,BSTEventSink<PickRefUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PickRefUpdateEvent> *>   bstarrayalg.h:305
namespace f4m_140228fe0 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent>*, BSTEventSink<PickRefUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefUpdateEvent* a, const BSTEventSinkPickRefUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_15(BSTEventSinkPickRefUpdateEventPtrArray& array, BSTEventSinkPickRefUpdateEvent*& key, BSTEventSinkPickRefUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPickRefUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140228fe0
