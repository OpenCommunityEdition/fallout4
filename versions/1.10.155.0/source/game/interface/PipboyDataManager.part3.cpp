#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <cstdint>
#include <new>
#include "TESForm.h"

// @f4 0x140c09630
// BSTEventSink<TESLocationClearedEvent>::`scalar deleting destructor'
namespace f4m_140c09640 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct TESLocationClearedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UTESLocationClearedEvent@@@@)
template <>
class BSTEventSink<TESLocationClearedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESLocationClearedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESLocationClearedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<TESLocationClearedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c09640

// @f4 0x140c09680
// BSTEventSink<TESTrackedStatsEvent>::`scalar deleting destructor'
namespace f4m_140c09690 {
struct TESTrackedStatsEvent;
struct MemoryManager;
struct TrackedStatsEventSink;

struct TrackedStatsSinkVTable
{
    TrackedStatsEventSink* (*destroy)(TrackedStatsEventSink* sink, uint32_t flags);
    uint32_t (*process)(TrackedStatsEventSink* sink, const TESTrackedStatsEvent& event, void* source);
};

struct TrackedStatsEventSink
{
    const TrackedStatsSinkVTable* vtable;
};

extern const TrackedStatsSinkVTable DAT_142d2a260;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

TrackedStatsEventSink* BSTEventSink_scalar_deleting_destructor(TrackedStatsEventSink* sink, uint32_t flags)
{
    sink->vtable = &DAT_142d2a260;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_140c09690
