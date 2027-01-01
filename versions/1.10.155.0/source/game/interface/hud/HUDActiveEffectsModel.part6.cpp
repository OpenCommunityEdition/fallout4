#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"

// @f4 0x140a0b2b0
// Find<BSTEventSink<EndLoadGameEvent> *,ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *,BSTEventSink<EndLoadGameEvent> *>,BSTArrayHeapAllocator,BSTEventSink<EndLoadGameEvent> *>   bstarrayalg.h:197
namespace f4m_140a0b2c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a0b2c0

// @f4 0x140a0b300
// Find<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator,BSTEventSink<EndLoadGameEvent> *>   bstarrayalg.h:220
namespace f4m_140a0b310 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a0b310

// @f4 0x140a0b500
// BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a0b510 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a604a0;   // the static object
extern LazyResult* DAT_145a60490;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60490) {
        DAT_145a60490 = BSTGlobalEvent_EventSource_ctor(&DAT_145a604a0, argument);
    }
}
}   // namespace f4m_140a0b510

// @f4 0x140a0b530
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent> > > >::InitSDM<BSTGlobalEvent::KillSDMEventSo   bstsingleton.h:111
namespace f4m_140a0b540 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a604a0;   // the static object
extern LazyResult* DAT_145a60490;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60490) {
        DAT_145a60490 = BSTGlobalEvent_EventSource_ctor(&DAT_145a604a0, argument);
    }
}
}   // namespace f4m_140a0b540

// @f4 0x140a0b560
// IsInArray<BSTEventSink<EndLoadGameEvent> *,ArrayEqualFunctor<BSTEventSink<EndLoadGameEvent> *,BSTEventSink<EndLoadGameEvent> *>,BSTArrayHeapAllocator,BSTEventSink<EndLoadGameEvent> *>   bstarrayalg.h:305
namespace f4m_140a0b570 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_f(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a0b570

// @f4 0x140a0b5c0
// IsInArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator,BSTEventSink<EndLoadGameEvent> *>   bstarrayalg.h:310
namespace f4m_140a0b5d0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a0b5d0

// @f4 0x140a0b750
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a0b760 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a0b760

// @f4 0x140a0b830
// BSTEventSource<EndLoadGameEvent>::BSTEventSource<EndLoadGameEvent>   bstevent.h:126
namespace f4m_140a0b840 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A0B840 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A0B840();
};

// Starts unlocked with empty lists.
LockedLists140A0B840::LockedLists140A0B840() : flag(false)
{
}
}   // namespace f4m_140a0b840

// @f4 0x140a0bb60
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a0bb70 {
struct BSTEventSinkEndLoadGameEvent;  // BSTEventSink<EndLoadGameEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<EndLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkEndLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkEndLoadGameEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a0bb70

// @f4 0x140a0bca0
// BSTEventSource<EndLoadGameEvent>::~BSTEventSource<EndLoadGameEvent>
namespace f4m_140a0bcb0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a0bcb0

// @f4 0x140a0be40
// BSTGlobalEvent::EventSource<EndLoadGameEvent>::~EventSource<EndLoadGameEvent>
namespace f4m_140a0be50 {
struct RegisteredObject140a0be50 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60490;

void BSTGlobalEvent_EventSource_dtor(RegisteredObject140a0be50* self)
{
    BSTEventSource_dtor(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60490 = nullptr;
}
}   // namespace f4m_140a0be50

// @f4 0x140a0bf80
// BSTEventSink<EndLoadGameEvent>::`scalar deleting destructor'
namespace f4m_140a0bf90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct EndLoadGameEvent;

// src: RTTI (BSTEventSink<EndLoadGameEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<EndLoadGameEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a0bf90

// @f4 0x140a0c0d0
// BSTGlobalEvent::EventSource<EndLoadGameEvent>::`scalar deleting destructor'
namespace f4m_140a0c0e0 {
extern void* DAT_145a60490;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfEndLoadGameEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfEndLoadGameEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60490 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a0c0e0

// @f4 0x140a0c220
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a0c230 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a0c230

// @f4 0x140a0c380
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a0c390 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a0c390

// @f4 0x140a0c530
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a0c540 {
struct BSTEventSinkEndLoadGameEvent;  // BSTEventSink<EndLoadGameEvent>

// BSTArray<BSTEventSink<EndLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkEndLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkEndLoadGameEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a0c540

// @f4 0x140a0c780
// BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a0c790 {
// BSTGlobalEvent::EventSource<EndLoadGameEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceEndLoadGameEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceEndLoadGameEvent();
};

extern BSTGlobalEvent_EventSourceEndLoadGameEvent* g_145a60490;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceEndLoadGameEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceEndLoadGameEventSingleton::KillSDM()
{
    if (g_145a60490) {
        g_145a60490->~BSTGlobalEvent_EventSourceEndLoadGameEvent();
        g_145a60490 = nullptr;
    }
}
}   // namespace f4m_140a0c790

// @f4 0x140a0c7b0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a0c7c0 {
// BSTGlobalEvent::EventSource<EndLoadGameEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceEndLoadGameEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceEndLoadGameEvent();
};

extern BSTGlobalEvent_EventSourceEndLoadGameEvent* g_145a60490;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>
struct BSTGlobalEvent_EventSourceEndLoadGameEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceEndLoadGameEventSDMBase::KillSDM()
{
    if (g_145a60490) {
        g_145a60490->~BSTGlobalEvent_EventSourceEndLoadGameEvent();
        g_145a60490 = nullptr;
    }
}
}   // namespace f4m_140a0c7c0

// @f4 0x140a0c7e0
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a0c7f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a0c7f0

// @f4 0x140a0cbf0
// BSTGlobalEvent::EventSource<EndLoadGameEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a0cc00 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct EndLoadGameEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_3(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<EndLoadGameEvent >* g_145a60490;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<EndLoadGameEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a60490) {
        g_145a60490->~EventSource();
        g_145a60490 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a0cc00

// @f4 0x140a0ccb0
// BSTEventSource<EndLoadGameEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a0ccc0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a0ccc0

// @f4 0x140a0d1f0
// BSTArray<BSTEventSink<EndLoadGameEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a0d200 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a0d200

// @f4 0x140a0d500
// BSTEventSource<EndLoadGameEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a0d510 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a0d510
