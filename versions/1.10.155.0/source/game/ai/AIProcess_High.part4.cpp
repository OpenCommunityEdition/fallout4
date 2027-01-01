#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include <new>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSFixedString.h"
#include <float.h>
#include <type_traits>
#include "NiAVObject.h"
#include "BSFaceGenAnimationData.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "Setting.h"
#include "BSPointerHandle.h"
#include <string.h>
#include "TESObjectREFR.h"
#include <atomic>
#include "BSTArray_inst.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include <windows.h>

// @f4 0x140e6b3d0
// BSTEventSink<BGSEventProcessedEvent>::`scalar deleting destructor'
namespace f4m_140e6b3e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSEventProcessedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSEventProcessedEvent@@@@)
template <>
class BSTEventSink<BGSEventProcessedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSEventProcessedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSEventProcessedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSEventProcessedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e6b3e0
