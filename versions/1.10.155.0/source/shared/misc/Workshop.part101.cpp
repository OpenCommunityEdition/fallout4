#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140229270
// IsInArray<BSTEventSink<Workshop::PowerOnEvent> *,BSTArrayHeapAllocator,BSTEventSink<Workshop::PowerOnEvent> *>   bstarrayalg.h:310
namespace f4m_140229280 {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_7(BSTEventSinkWorkshop_PowerOnEventPtrArray& array, BSTEventSinkWorkshop_PowerOnEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140229280
