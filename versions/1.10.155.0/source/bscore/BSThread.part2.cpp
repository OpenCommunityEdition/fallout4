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

// @f4 0x141b1cf90
// BSThread::ThreadProc   bsthread.cpp:71
namespace f4m_141b1cfa0 {
class BSThread;

int BSThread_ThreadProc(const BSThread*)
{
    return 0;
}
}   // namespace f4m_141b1cfa0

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

// @f4 0x141b1d050
// BSThreadEvent::RegisterSink   bsthread.cpp:46
namespace f4m_141b1d060 {
struct Service_141b1d060
{
    char pad00[8];
    char sub[8];                // 0x08
};

extern Service_141b1d060* DAT_145b5bd38;

void BSTEventSource_RegisterSink(void* sub, void* arg);

void BSThreadEvent_RegisterSink(void* arg)
{
    if (DAT_145b5bd38)
        BSTEventSource_RegisterSink(DAT_145b5bd38->sub, arg);
}
}   // namespace f4m_141b1d060

// @f4 0x141b1d070
// BSThreadEvent::UnregisterSink   bsthread.cpp:54
namespace f4m_141b1d080 {
// src: reasoned; the global at 0x145b5bd38 keeps a list at +8
struct Registry_145b5bd38 {
    void* unk00;     // 00
    char list[8];    // 08
};

extern Registry_145b5bd38* DAT_145b5bd38;

void BSTEventSource_UnregisterSink(void* list, void* item);

// src: reasoned; BSTEventSource_UnregisterSink on the global registry list with the item, when the registry exists. Name unknown.
void BSThreadEvent_UnregisterSink(void* item)
{
    Registry_145b5bd38* registry = DAT_145b5bd38;
    if (registry) {
        BSTEventSource_UnregisterSink(registry->list, item);
    }
}
}   // namespace f4m_141b1d080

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

// @f4 0x141b1d480
// BSTEventSource<BSThreadEvent::ThreadEvent>::~BSTEventSource<BSThreadEvent::ThreadEvent>
namespace f4m_141b1d490 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141b1d490

// @f4 0x141b1d5c0
// BSThreadEvent::`anonymous namespace'::Source::`scalar deleting destructor'
namespace f4m_141b1d5d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0b418[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b5bd38;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTEventSource_dtor(void*, int);

void* BSThreadEvent_Source_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e0b418;
    DAT_145b5bd38 = 0;
    BSTEventSource_dtor(&apArg1->m8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b1d5d0

// @f4 0x141b1d730
// BSTSingletonSDM<BSThreadEvent::`anonymous namespace'::Source,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141b1d740 {
extern unsigned char DAT_145b5bd40[];
extern void* DAT_145b5bd38;
void* BSThreadEvent_Source_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145b5bd38 == 0)
    {
        DAT_145b5bd38 = BSThreadEvent_Source_ctor(DAT_145b5bd40);
    }
}
}   // namespace f4m_141b1d740

// @f4 0x141b1d760
// BSTSingletonSDMBase<BSTSDMTraits<BSThreadEvent::`anonymous namespace'::Source,BSTSingletonSDMOpStaticBuffer<BSThreadEvent::`anonymous namespace'::Source> > >::InitSDM   bstsingleton.h:101
namespace f4m_141b1d770 {
extern unsigned char DAT_145b5bd40[];
extern void* DAT_145b5bd38;
void* BSThreadEvent_Source_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145b5bd38 == 0)
    {
        DAT_145b5bd38 = BSThreadEvent_Source_ctor(DAT_145b5bd40);
    }
}
}   // namespace f4m_141b1d770

// @f4 0x141b1d790
// BSTSingletonSDM<BSThreadEvent::`anonymous namespace'::Source,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b1d7a0 {
// BSThreadEvent::`anonymous_namespace'::Source: the singleton object (destroyed through its virtual destructor).
class BSThreadEvent_Anonymous_namespace_Source {
public:
    virtual ~BSThreadEvent_Anonymous_namespace_Source();
};

extern BSThreadEvent_Anonymous_namespace_Source* g_145b5bd38;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSThreadEvent::`anonymous_namespace'::Source,BSTSingletonSDMOpStaticBuffer>
struct BSThreadEvent_Anonymous_namespace_SourceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSThreadEvent_Anonymous_namespace_SourceSDM::KillSDM()
{
    if (g_145b5bd38) {
        g_145b5bd38->~BSThreadEvent_Anonymous_namespace_Source();
        g_145b5bd38 = nullptr;
    }
}
}   // namespace f4m_141b1d7a0

// @f4 0x141b1d7c0
// BSTSingletonSDMBase<BSTSDMTraits<BSThreadEvent::`anonymous namespace'::Source,BSTSingletonSDMOpStaticBuffer<BSThreadEvent::`anonymous namespace'::Source> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b1d7d0 {
// BSThreadEvent::`anonymous_namespace'::Source: the singleton object (destroyed through its virtual destructor).
class BSThreadEvent_Anonymous_namespace_Source {
public:
    virtual ~BSThreadEvent_Anonymous_namespace_Source();
};

extern BSThreadEvent_Anonymous_namespace_Source* g_145b5bd38;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSThreadEvent::`anonymous_namespace'::Source,BSTSingletonSDMOpStaticBuffer<BSThreadEvent::`anonymous_namespace'::Source>>>
struct BSThreadEvent_Anonymous_namespace_SourceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSThreadEvent_Anonymous_namespace_SourceSDMBase::KillSDM()
{
    if (g_145b5bd38) {
        g_145b5bd38->~BSThreadEvent_Anonymous_namespace_Source();
        g_145b5bd38 = nullptr;
    }
}
}   // namespace f4m_141b1d7d0
