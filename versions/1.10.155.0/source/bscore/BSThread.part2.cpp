#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x141b1cfa0
// BSThread::CallThreadProc   bsthread.cpp:77
namespace f4m_141b1cfb0 {
struct Operation;

enum OperationPhase
{
    kStarting,
    kFinished
};

struct OperationEvent
{
    Operation* operation;
    OperationPhase phase;
};

struct OperationEventSource
{
    void BSTEventSource_Notify(const OperationEvent& event);
};

struct OperationObserver
{
    void* vtable;
    OperationEventSource events;
};

extern OperationObserver* DAT_145b5bd38;

inline void NotifyOperation(Operation* operation, OperationPhase phase)
{
    OperationObserver* observer = DAT_145b5bd38;
    if (observer)
    {
        OperationEvent event = { operation, phase };
        observer->events.BSTEventSource_Notify(event);
    }
}

struct Operation
{
    virtual ~Operation();
    virtual uint32_t Execute();

    uint32_t BSThread_CallThreadProc();
};

uint32_t Operation::BSThread_CallThreadProc()
{
    NotifyOperation(this, kStarting);
    uint32_t result = Execute();
    NotifyOperation(this, kFinished);
    return result;
}
}   // namespace f4m_141b1cfb0

// @f4 0x141b1d020
// BSThreadEvent::InitSDM   bsthread.cpp:41
namespace f4m_141b1d030 {
extern void* DAT_145b5bd38;
extern void* DAT_145b5bd40;

void* BSThreadEvent_Source_ctor(void** list);

// Thread start and shutdown notifications.  src: modding community (CommonLibF4 BSThreadEvent)
struct BSThreadEvent {
    static void InitSDM();
};

// Sets up the thread event's shared data the first time it is needed.  src: modding community (CommonLibF4 + Address Library)
void BSThreadEvent::InitSDM()
{
    if (!DAT_145b5bd38) {
        DAT_145b5bd38 = BSThreadEvent_Source_ctor(&DAT_145b5bd40);
    }
}
}   // namespace f4m_141b1d030

// @f4 0x141b1d090
// BSThreadEvent::KillSDM   bsthread.cpp:62
namespace f4m_141b1d0a0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b5bd38;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSThreadEvent_KillSDM() {
    if (DAT_145b5bd38) {
        DAT_145b5bd38->Destroy(false);
        DAT_145b5bd38 = nullptr;
    }
}
}   // namespace f4m_141b1d0a0

// @f4 0x141b1d370
// BSThreadEvent::`anonymous namespace'::Source::Source   bsthread.cpp:35
namespace f4m_141b1d380 {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

extern void* DAT_145b5bd38;
extern const void* const DAT_142e0b418[];

namespace BSThreadEvent {
namespace {

struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Source {
    Source();

    const void* const* vftable;
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
    uint8_t pad59[7];
};

// src: PC_PDB_2019 0x141b1d380
Source::Source() : notifying(false)
{
    void* storage = reinterpret_cast<uint8_t*>(this) + 0x60;
    DAT_145b5bd38 = storage ? reinterpret_cast<uint8_t*>(storage) - 0x60 : nullptr;
    vftable = DAT_142e0b418;
}

}
}
}   // namespace f4m_141b1d380
