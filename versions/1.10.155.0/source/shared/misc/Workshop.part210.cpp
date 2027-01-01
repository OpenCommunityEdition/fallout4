#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140229030
// IsInArray<BSTEventSink<PickRefUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<PickRefUpdateEvent> *>   bstarrayalg.h:310
namespace f4m_140229040 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_f(BSTEventSinkPickRefUpdateEventPtrArray& array, BSTEventSinkPickRefUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPickRefUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140229040
