#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include "BSSimpleList.h"
#include <stdint.h>
#include "Setting.h"
#include "TESForm.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "NiPoint3.h"
#include <type_traits>
#include "BSPointerHandle.h"
#include <stdarg.h>
#include <stdio.h>
#include "TESObjectREFR.h"
#include <atomic>

// @f4 0x140c99830
// BSTEventSink<TESLoadGameEvent>::`scalar deleting destructor'
namespace f4m_140c99840 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct TESLoadGameEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UTESLoadGameEvent@@@@)
template <>
class BSTEventSink<TESLoadGameEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESLoadGameEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESLoadGameEvent>* object, unsigned int flags)
{
    object->BSTEventSink<TESLoadGameEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c99840
