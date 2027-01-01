#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x140a2bbb0
// <lambda_a4ba6ccc50f846d66371908ee2f92103>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a2bbc0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_a4ba6ccc_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2bbc0

// @f4 0x140a2bc30
// <lambda_58cd7102786d45452aafc36ac49d7e62>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a2bc40 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_58cd7102_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a2bc40

// @f4 0x140a2bcc0
// <lambda_77e58088e7b152de30f49bce6ac1f598>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a2bcd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_77e58088_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a2bcd0

// @f4 0x140a2bd10
// <lambda_77e58088e7b152de30f49bce6ac1f598>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a2bd20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_77e58088(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a2bd20

// @f4 0x140a2bd90
// <lambda_624b43d834e36b08a598e6de54bdc977>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a2bda0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_624b43d8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a2bda0

// @f4 0x140a2bdb0
// <lambda_624b43d834e36b08a598e6de54bdc977>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a2bdc0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_624b43d8(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a2bdc0

// @f4 0x140a2be60
// Find<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDEnemyHea   bstarrayalg.h:197
namespace f4m_140a2be70 {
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
}   // namespace f4m_140a2be70

// @f4 0x140a2beb0
// Find<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *>   bstarrayalg.h:220
namespace f4m_140a2bec0 {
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
}   // namespace f4m_140a2bec0

// @f4 0x140a2bf00
// Find<BSTEventSink<HUDEnemyHealthDisplayEvent> *,ArrayEqualFunctor<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTEventSink<HUDEnemyHealthDisplayEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDEnemyHeal   bstarrayalg.h:197
namespace f4m_140a2bf10 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_3(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a2bf10

// @f4 0x140a2bf50
// Find<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDEnemyHealthDisplayEvent> *>   bstarrayalg.h:220
namespace f4m_140a2bf60 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a2bf60

// @f4 0x140a2bfa0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a2bfb0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61060;   // the static object
extern LazyResult* DAT_145a60fe8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60fe8) {
        DAT_145a60fe8 = BSTGlobalEvent_EventSource_ctor(&DAT_145a61060, argument);
    }
}
}   // namespace f4m_140a2bfb0

// @f4 0x140a2bfd0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a2bfe0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60ff0;   // the static object
extern LazyResult* DAT_145a60fe0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a60fe0) {
        DAT_145a60fe0 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60ff0, argument);
    }
}
}   // namespace f4m_140a2bfe0

// @f4 0x140a2c000
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyH   bstsingleton.h:111
namespace f4m_140a2c010 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61060;   // the static object
extern LazyResult* DAT_145a60fe8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a60fe8) {
        DAT_145a60fe8 = BSTGlobalEvent_EventSource_ctor(&DAT_145a61060, argument);
    }
}
}   // namespace f4m_140a2c010

// @f4 0x140a2c030
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent> > > >::InitSDM<BSTGlobalE   bstsingleton.h:111
namespace f4m_140a2c040 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60ff0;   // the static object
extern LazyResult* DAT_145a60fe0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a60fe0) {
        DAT_145a60fe0 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a60ff0, argument);
    }
}
}   // namespace f4m_140a2c040

// @f4 0x140a2c060
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTEventSink<BSTValueRequestEvent<HUDEne   bstarrayalg.h:305
namespace f4m_140a2c070 {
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
}   // namespace f4m_140a2c070

// @f4 0x140a2c0c0
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *>   bstarrayalg.h:310
namespace f4m_140a2c0d0 {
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
}   // namespace f4m_140a2c0d0

// @f4 0x140a2c120
// IsInArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *,ArrayEqualFunctor<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTEventSink<HUDEnemyHealthDisplayEvent> *>,BSTArrayHeapAllocator,BSTEventSink<HUDEnem   bstarrayalg.h:305
namespace f4m_140a2c130 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_3(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a2c130

// @f4 0x140a2c180
// IsInArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDEnemyHealthDisplayEvent> *>   bstarrayalg.h:310
namespace f4m_140a2c190 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_4(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a2c190

// @f4 0x140a2c1e0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >   bstglobalevent.h:86
namespace f4m_140a2c1f0 {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Descriptor
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* DAT_145a60fe8;
extern Descriptor* DAT_1458cec18;
extern unsigned char DAT_145a61060[];

Singleton* BSTGlobalEvent_EventSource_ctor(void* source, void* descriptor);
void* BSTEventSource_Notify(void* object, void* context);

void* BSTGlobalEvent_Notify(void* context)
{
    Singleton* singleton = DAT_145a60fe8;
    if (singleton == NULL)
    {
        singleton = BSTGlobalEvent_EventSource_ctor(DAT_145a61060, &DAT_1458cec18->unknown010);
        DAT_145a60fe8 = singleton;
    }
    return BSTEventSource_Notify(&singleton->unknown010, context);
}
}   // namespace f4m_140a2c1f0

// @f4 0x140a2c2a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a2c2b0 {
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
}   // namespace f4m_140a2c2b0

// @f4 0x140a2c2c0
// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a2c2d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a2c2d0

// @f4 0x140a2c310
// BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >::BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >   bstevent.h:126
namespace f4m_140a2c320 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a2c320 {
public:
    BSTEventSource_140a2c320();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a2c320::BSTEventSource_140a2c320() : notifying(false)
{
}
}   // namespace f4m_140a2c320

// @f4 0x140a2c380
// BSTEventSource<HUDEnemyHealthDisplayEvent>::BSTEventSource<HUDEnemyHealthDisplayEvent>   bstevent.h:126
namespace f4m_140a2c390 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a2c390 {
public:
    BSTEventSource_140a2c390();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a2c390::BSTEventSource_140a2c390() : notifying(false)
{
}
}   // namespace f4m_140a2c390

// @f4 0x140a2c540
// BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTValueEventSink<HUDEnemyHealthDisplayEvent>   bstvalueevent.h:192
namespace f4m_140a2c550 {
// vtable of BSTValueEventSink<HUDEnemyHealthDisplayEvent> (src: RTTI)
extern const void* const DAT_142d15458[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a2c550 {
    const void* const* vtable;
    SinkVtableSlot140a2c550() : vtable(DAT_142d15458) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a2c550 {
    bool value;
    SinkFlag140a2c550() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a2c550 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a2c550() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDEnemyHealthDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDEnemyHealthDisplayEvent {
public: // members
    BSTValueEventSink_HUDEnemyHealthDisplayEvent();

    SinkVtableSlot140a2c550 vtable;
    uint8_t value[24];
    SinkFlag140a2c550 hasValue;
    uint8_t pad21[7];
    SinkFlag140a2c550 pending;
    uint8_t pad29[7];
    SinkLock140a2c550 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a60fe0;
extern char* DAT_145a60fe8;
extern uint8_t DAT_145a60ff0[];
extern uint8_t DAT_145a61060[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink(void* source, BSTValueEventSink_HUDEnemyHealthDisplayEvent* sink);
void BSTEventSource_Notify(void* source, BSTValueEventSink_HUDEnemyHealthDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDEnemyHealthDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDEnemyHealthDisplayEvent::BSTValueEventSink_HUDEnemyHealthDisplayEvent()
{
    char* source = DAT_145a60fe0;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_2(DAT_145a60ff0, DAT_1458cec18 + 0x10);
        DAT_145a60fe0 = source;
    }
    BSTEventSource_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDEnemyHealthDisplayEvent* self = this;
    char* requests = DAT_145a60fe8;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor(DAT_145a61060, DAT_1458cec18 + 0x10);
        DAT_145a60fe8 = requests;
    }
    BSTEventSource_Notify(requests + 0x10, &self);
}
}   // namespace f4m_140a2c550

// @f4 0x140a2c6b0
// BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>::EventSource<HUDEnemyHealthDisplayEvent>   bstglobalevent.h:112
namespace f4m_140a2c6c0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A BSTArray of event sink pointers (heap allocator + element count).
struct BSTEventSinkPtrArray
{
    BSTEventSinkPtrArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

struct EventSourceLock
{
    EventSourceLock()
    {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

// src: RTTI
template <class Event>
class BSTEventSource
{
public:
    BSTEventSource() : notifying(false)
    {
    }

    EventSourceLock      lock;                // 00
    BSTEventSinkPtrArray sinks;               // 08
    BSTEventSinkPtrArray pendingRegisters;    // 20
    BSTEventSinkPtrArray pendingUnregisters;  // 38
    bool                 notifying;           // 50
};

// Where each singleton keeps its instance pointer.
template <class T>
struct BSTSDMTraits;

// src: modding community
template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSDMTraits<T>::Instance() = static_cast<T*>(this); }

    bool pad08;
};

class HUDEnemyHealthDisplayEvent;

// src: RTTI
namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTSingletonSDM<EventSource<Event> >,
                        public BSTEventSink<KillSDMEvent>,
                        public BSTEventSource<Event>
    {
    public:
        EventSource(BSTEventSource<KillSDMEvent>* killSDMSource);
        virtual int ProcessEvent(const KillSDMEvent& event, void* source);
    };
}

void BSTEventSource_RegisterSink_2(BSTEventSource<BSTGlobalEvent::KillSDMEvent>* source, BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);

extern BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>* DAT_145a60fe0;

template <>
struct BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent> >
{
    static BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>*& Instance() { return DAT_145a60fe0; }
};

template <class Event>
BSTGlobalEvent::EventSource<Event>::EventSource(BSTEventSource<KillSDMEvent>* killSDMSource)
{
    BSTEventSource_RegisterSink_2(killSDMSource, this);
}

template BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>::EventSource(BSTEventSource<KillSDMEvent>*);
}   // namespace f4m_140a2c6c0

// @f4 0x140a2c7d0
// HUDEnemyHealthDisplayData::HUDEnemyHealthDisplayData
namespace f4m_140a2c7e0 {
// src: reasoned name. A string followed by plain fields.
struct NamedRecord44_3B {
    void* name;      // 00  string
    uint32_t first;  // 08
    uint32_t second; // 0C
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void BSFixedString_ctor(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string with
// 0x141b41d70 and the plain fields one by one; returns the copy.
NamedRecord44_3B* HUDEnemyHealthDisplayData_ctor(NamedRecord44_3B* record, const NamedRecord44_3B* other)
{
    BSFixedString_ctor(&record->name, &other->name);
    record->first = other->first;
    record->second = other->second;
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace f4m_140a2c7e0

// @f4 0x140a2c820
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a2c830 {
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a2c830

// @f4 0x140a2c860
// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a2c870 {
struct BSTEventSinkHUDEnemyHealthDisplayEvent;  // BSTEventSink<HUDEnemyHealthDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDEnemyHealthDisplayEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a2c870

// @f4 0x140a2c8d0
// BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >::~BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >
namespace f4m_140a2c8e0 {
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
}   // namespace f4m_140a2c8e0

// @f4 0x140a2c970
// BSTEventSource<HUDEnemyHealthDisplayEvent>::~BSTEventSource<HUDEnemyHealthDisplayEvent>
namespace f4m_140a2c980 {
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
    void BSTEventSource_dtor_2();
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

void ObjectStub::BSTEventSource_dtor_2()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a2c980

// @f4 0x140a2ca10
// BSTOptional<HUDEnemyHealthDisplayData>::~BSTOptional<HUDEnemyHealthDisplayData>   bstoptional.h:178
namespace f4m_140a2ca20 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a2ca20

// @f4 0x140a2ca90
// BSTValueEventSink<HUDEnemyHealthDisplayEvent>::~BSTValueEventSink<HUDEnemyHealthDisplayEvent>   bstvalueevent.h:201
namespace f4m_140a2caa0 {
template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (HUDEnemyHealthDisplayEvent): the event, seen only as its 0x18 bytes.
class HUDEnemyHealthDisplayEvent {
public:
    char unk[0x18];
};

struct LazyResult;
extern LazyResult* DAT_145a60fe0;  // the event's value source (declared as elsewhere in this unit)

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source
void BSFixedString_dtor(HUDEnemyHealthDisplayEvent* value) throw();  // destroys the value

// src: reasoned name. Destroys a sink's kept value, when there is one, as it goes out of scope.
struct KeptValueRelease_HUDEnemyHealthDisplayEvent {
    ~KeptValueRelease_HUDEnemyHealthDisplayEvent()
    {
        if (*present) {
            BSFixedString_dtor(value);
            *present = false;
        }
    }

    HUDEnemyHealthDisplayEvent* value;
    bool* present;
};

// Takes the sink off the value source; the kept value is destroyed last.
template <>
inline BSTValueEventSink<HUDEnemyHealthDisplayEvent>::~BSTValueEventSink()
{
    KeptValueRelease_HUDEnemyHealthDisplayEvent release = { &value, &hasValue };
    if (DAT_145a60fe0) {
        BSTEventSource_UnregisterSink(reinterpret_cast<BSTValueEventSourceSingleton<HUDEnemyHealthDisplayEvent>*>(DAT_145a60fe0)->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<HUDEnemyHealthDisplayEvent>'s destructor, written out as a free function).
void BSTValueEventSink_dtor(BSTValueEventSink<HUDEnemyHealthDisplayEvent>* sink)
{
    sink->BSTValueEventSink<HUDEnemyHealthDisplayEvent>::~BSTValueEventSink();
}
}   // namespace f4m_140a2caa0

// @f4 0x140a2caf0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >::~EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >
namespace f4m_140a2cb00 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60fe8;

struct EventSource140a2cb00 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a2cb00::BSTGlobalEvent_EventSource_dtor()
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a60fe8 = NULL;
}
}   // namespace f4m_140a2cb00

// @f4 0x140a2cb20
// BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>::~EventSource<HUDEnemyHealthDisplayEvent>
namespace f4m_140a2cb30 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60fe0;

struct EventSource140a2cb30 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_2();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a2cb30::BSTGlobalEvent_EventSource_dtor_2()
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_145a60fe0 = NULL;
}
}   // namespace f4m_140a2cb30

// @f4 0x140a2cb50
// BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData::~BSTEventValueData
namespace f4m_140a2cb60 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTValueEventSink_BSTEventValueData_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a2cb60

// @f4 0x140a2cb80
// HUDEnemyHealthMeter::~HUDEnemyHealthMeter
namespace f4m_140a2cb90 {
// Destructor of a HUD element record (name unknown): its two Scaleform values (+0x418, +0x368, destroyed by
// BSGFxShaderFXTarget_dtor), its value event sink for HUDEnemyHealthDisplayEvent (+0x330: unregisters from the global source
// DAT_145a60fe0 via BSTEventSource_UnregisterSink and drops its stored event), then the first part (+0, HUDMeterBase_dtor).
// src: RTTI (BSTEventSink<HUDEnemyHealthDisplayEvent>, BSTValueEventSink<HUDEnemyHealthDisplayEvent>)

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (HUDEnemyHealthDisplayEvent)
class HUDEnemyHealthDisplayEvent
{
public:
    BSFixedString name;   // 00
    float health;         // 08
    uint32_t unk0c;       // 0c
    bool display;         // 10
};

struct EventSource140a2cb90
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource140a2cb90* DAT_145a60fe0;   // the HUDEnemyHealthDisplayEvent source
void BSTEventSource_UnregisterSink(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    ~BSTOptional()
    {
        if (hasValue) {
            ((T*)storage)->~T();
            hasValue = false;
        }
    }

    union
    {
        char storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource140a2cb90* source = DAT_145a60fe0;
        if (source)
            BSTEventSource_UnregisterSink(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart140a2cb90
{
    ~FirstPart140a2cb90() throw() { HUDMeterBase_dtor(); }
    void HUDMeterBase_dtor() throw();

    char unk00[0x330];
};

// src: Scaleform SDK (GFx::Value)
struct ScaleformValue140a2cb90
{
    ~ScaleformValue140a2cb90() throw() { BSGFxShaderFXTarget_dtor(); }
    void BSGFxShaderFXTarget_dtor() throw();

    char unk00[0x30];
};

struct Record140a2cb90
{
    ~Record140a2cb90();

    FirstPart140a2cb90 first;                                     // 000
    BSTValueEventSink<HUDEnemyHealthDisplayEvent> healthSink;     // 330
    char unk358[0x368 - 0x358];
    ScaleformValue140a2cb90 firstValue;                           // 368
    char unk398[0x418 - 0x398];
    ScaleformValue140a2cb90 secondValue;                          // 418
};

Record140a2cb90::~Record140a2cb90()
{
}
}   // namespace f4m_140a2cb90

// @f4 0x140a2cc10
// BSTOptional<HUDEnemyHealthDisplayData>::operator=   bstoptional.h:200
namespace f4m_140a2cc20 {
// src: reasoned name. An optional value (0x18 bytes) with its flag at +0x18.
struct AssignedOptional18 {
    char value[0x18];  // 00
    bool present;        // 18
};

void BSTOptional_SetValue(AssignedOptional18* optional, const AssignedOptional18* other);  // takes the other's value
void BSFixedString_dtor(AssignedOptional18* optional);  // destroys the value

// src: reasoned name (one instance of an optional assignment template, written out). Takes the other's value when it
// has one; otherwise destroys ours and marks the optional empty. Returns it.
AssignedOptional18* BSTOptional_op_assign(AssignedOptional18* optional, const AssignedOptional18* other)
{
    if (other != optional) {
        if (other->present) {
            BSTOptional_SetValue(optional, other);
        } else if (optional->present) {
            BSFixedString_dtor(optional);
            optional->present = false;
        }
    }
    return optional;
}
}   // namespace f4m_140a2cc20

// @f4 0x140a2cc50
// HUDEnemyHealthDisplayData::operator=
namespace f4m_140a2cc60 {
// src: reasoned name. A string followed by plain fields.
struct NamedRecord44_3B {
    void* name;      // 00  string
    uint32_t first;  // 08
    uint32_t second; // 0C
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void BSFixedString_op_assign(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string with
// 0x141b41ed0 and the plain fields one by one; returns the copy.
NamedRecord44_3B* HUDEnemyHealthDisplayData_op_assign(NamedRecord44_3B* record, const NamedRecord44_3B* other)
{
    BSFixedString_op_assign(&record->name, &other->name);
    record->first = other->first;
    record->second = other->second;
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace f4m_140a2cc60

// @f4 0x140a2cd20
// BSTEventSink<HUDEnemyHealthDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a2cd30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDEnemyHealthDisplayEvent;

// src: RTTI (BSTEventSink<HUDEnemyHealthDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDEnemyHealthDisplayEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a2cd30

// @f4 0x140a2ce10
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140a2ce20 {
extern void* DAT_145a60fe8;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void BSTEventSource_dtor(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_scalar_deleting_destructor(EventSinkObject* object, uint32_t flags)
{
    BSTEventSource_dtor(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a60fe8 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a2ce20

// @f4 0x140a2ce80
// BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a2ce90 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a60fe0;

struct EventSource140a2ce90 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a2ce90* BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a2ce90* EventSource140a2ce90::BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(uint32_t flags)
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_145a60fe0 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a2ce90

// @f4 0x140a2cef0
// HUDEnemyHealthDisplayData::`scalar deleting destructor'
namespace f4m_140a2cf00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* HUDEnemyHealthDisplayData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a2cf00

// @f4 0x140a2cf50
// HUDEnemyHealthMeter::`scalar deleting destructor'
namespace f4m_140a2cf60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDEnemyHealthMeter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDEnemyHealthMeter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDEnemyHealthMeter_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a2cf60

// @f4 0x140a2cfb0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a2cfc0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a2cfc0

// @f4 0x140a2d010
// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a2d020 {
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
}   // namespace f4m_140a2d020

// @f4 0x140a2d070
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a2d080 {
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent*));
}
}   // namespace f4m_140a2d080

// @f4 0x140a2d0b0
// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a2d0c0 {
struct BSTEventSinkHUDEnemyHealthDisplayEvent;  // BSTEventSink<HUDEnemyHealthDisplayEvent>

// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDEnemyHealthDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDEnemyHealthDisplayEvent*));
}
}   // namespace f4m_140a2d0c0

// @f4 0x140a2d0f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a2d100 {
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2d100

// @f4 0x140a2d120
// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a2d130 {
struct BSTEventSinkHUDEnemyHealthDisplayEvent;  // BSTEventSink<HUDEnemyHealthDisplayEvent>

// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDEnemyHealthDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2d130

// @f4 0x140a2d150
// BSTOptional<HUDEnemyHealthDisplayData>::ClearValue   bstoptional.h:187
namespace f4m_140a2d160 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_ClearValue(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a2d160

// @f4 0x140a2d260
// BSTOptional<HUDEnemyHealthDisplayData>::Create   bstoptional.h:348
namespace f4m_140a2d270 {
// The engine's fixed string; only its copy constructor is needed here.
// src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs) throw();

    void* handle;                    // 0x00
};

// A copyable record with a fixed string and a few tags.  src: reasoned name
struct Record {
    BSFixedString name;              // 0x00
    uint32_t a;                      // 0x08
    uint32_t b;                      // 0x0C
    uint8_t c;                       // 0x10
    uint8_t d;                       // 0x11
    uint8_t e;                       // 0x12
    uint8_t pad13[5];                // 0x13
    volatile uint8_t flag;           // 0x18
};

// Copies the record into the given storage and marks it ready.
// src: reasoned name
void BSTOptional_Create(Record* dest, const Record* src)
{
    if (dest) {
        new (&dest->name) BSFixedString(src->name);
        dest->a = src->a;
        dest->b = src->b;
        dest->c = src->c;
        dest->d = src->d;
        dest->e = src->e;
    }

    dest->flag = 1;
}
}   // namespace f4m_140a2d270

// @f4 0x140a2d300
// BSTOptional<HUDEnemyHealthDisplayData>::DestructValue   bstoptional.h:368
namespace f4m_140a2d310 {
struct CachedName
{
    const char* name;
    const void* owner;
    uint64_t state;
    bool valid;

    void BSTOptional_DestructValue();
};

void BSFixedString_dtor(const char** name);

void CachedName::BSTOptional_DestructValue()
{
    BSFixedString_dtor(&name);
    valid = false;
}
}   // namespace f4m_140a2d310

// @f4 0x140a2d320
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a2d330 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent* g_145a60fe8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEventSingleton::KillSDM()
{
    if (g_145a60fe8) {
        g_145a60fe8->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent();
        g_145a60fe8 = nullptr;
    }
}
}   // namespace f4m_140a2d330

// @f4 0x140a2d350
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a2d360 {
// BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent* g_145a60fe0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEventSingleton::KillSDM()
{
    if (g_145a60fe0) {
        g_145a60fe0->~BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent();
        g_145a60fe0 = nullptr;
    }
}
}   // namespace f4m_140a2d360

// @f4 0x140a2d380
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyH   bstsingleton.h:128
namespace f4m_140a2d390 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent* g_145a60fe8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEventSDMBase::KillSDM()
{
    if (g_145a60fe8) {
        g_145a60fe8->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDEnemyHealthDisplayEvent();
        g_145a60fe8 = nullptr;
    }
}
}   // namespace f4m_140a2d390

// @f4 0x140a2d3b0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a2d3c0 {
// BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent* g_145a60fe0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEventSDMBase::KillSDM()
{
    if (g_145a60fe0) {
        g_145a60fe0->~BSTGlobalEvent_EventSourceHUDEnemyHealthDisplayEvent();
        g_145a60fe0 = nullptr;
    }
}
}   // namespace f4m_140a2d3c0

// @f4 0x140a2d3e0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a2d3f0 {
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDEnemyHealthDisplayEvent*));
}
}   // namespace f4m_140a2d3f0

// @f4 0x140a2d410
// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a2d420 {
struct BSTEventSinkHUDEnemyHealthDisplayEvent;  // BSTEventSink<HUDEnemyHealthDisplayEvent>

// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDEnemyHealthDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDEnemyHealthDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDEnemyHealthDisplayEvent*));
}
}   // namespace f4m_140a2d420

// @f4 0x140a2d440
// BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >::Notify   bstevent.h:207
namespace f4m_140a2d450 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a2d450Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a2d450Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a2d450;
class Unknown140a2d450;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a2d450 {
public:
    virtual ~UnknownSink140a2d450();
    virtual int ProcessEvent(const UnknownEvent140a2d450* event, Unknown140a2d450* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a2d450 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a2d450*> sinks;
    BSTArray<UnknownSink140a2d450*> pendingRegisters;
    BSTArray<UnknownSink140a2d450*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a2d450* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a2d450::BSTEventSource_Notify(const UnknownEvent140a2d450* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a2d450

// @f4 0x140a2d760
// BSTValueEventSink<HUDEnemyHealthDisplayEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a2d770 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value whose first member is a BSFixedString, flag at +0x18.
struct OptionalStringValue18 {
    char value[0x18];  // 00
    bool present;      // 18
    char pad19[7];     // 19
};

// src: reasoned name. A value-event sink holding such a value, seen as its fields.
struct StringValueSinkFields {
    void* vtable;                 // 00
    OptionalStringValue18 value;  // 08
    bool changed;                 // 28
    char pad29[7];                // 29
    BSSpinLock lock;              // 30
};

void BSTOptional_SetValue(OptionalStringValue18* value, const OptionalStringValue18* other) throw();  // assigns a held value
void BSFixedString_dtor(void* string) throw();  // BSFixedString's destructor (releases the handle)

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, takes the value sent (or forgets the held one when the event has none) and marks
// it changed.
void BSTValueEventSink_OnEventReceived(StringValueSinkFields* sink, const OptionalStringValue18* event)
{
    BSAutoSpinLock locker(&sink->lock);
    OptionalStringValue18* held = &sink->value;
    if (event != held) {
        if (event->present) {
            BSTOptional_SetValue(held, event);
        } else if (held->present) {
            BSFixedString_dtor(held->value);
            held->present = false;
        }
    }
    sink->changed = true;
}
}   // namespace f4m_140a2d770

// @f4 0x140a2d7f0
// BSTValueEventSink<HUDEnemyHealthDisplayEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a2d800 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a2d800

// @f4 0x140a2d800
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a2d810 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a60fe8;
void BSTEventSource_UnregisterSink_2(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_UnregisterSink_2(target, source);
    if (DAT_145a60fe8) {
        DAT_145a60fe8->Destroy(false);
        DAT_145a60fe8 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a2d810

// @f4 0x140a2d840
// BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a2d850 {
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

class HUDEnemyHealthDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_2(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent >* g_145a60fe0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDEnemyHealthDisplayEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_2(this);
    if (g_145a60fe0) {
        g_145a60fe0->~EventSource();
        g_145a60fe0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a2d850

// @f4 0x140a2d9b0
// BSTEventSource<HUDEnemyHealthDisplayEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a2d9c0 {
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
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140a2d9c0

// @f4 0x140a2db60
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a2db70 {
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
}   // namespace f4m_140a2db70

// @f4 0x140a2dbc0
// BSTArray<BSTEventSink<HUDEnemyHealthDisplayEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a2dbd0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a2dbd0

// @f4 0x140a2dc20
// BSTOptional<HUDEnemyHealthDisplayData>::SetValue   bstoptional.h:242
namespace f4m_140a2dc30 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledFixedString {
    void* handle;  // 00
};

void BSFixedString_ctor(PooledFixedString* string, const PooledFixedString* other);  // BSFixedString's copy constructor
void BSFixedString_op_assign(PooledFixedString* string, const PooledFixedString* other);  // BSFixedString's assignment

// src: reasoned name. The value kept by the optional, as its members are copied.
struct SetValue_s0_48_4c_110_111_112 {
    PooledFixedString field00;  // 00
    uint32_t field08;  // 08
    uint32_t field0C;  // 0C
    uint8_t field10;  // 10
    uint8_t field11;  // 11
    uint8_t field12;  // 12
    char unk13[0x5];
};

// Constructs the value in place from the other one, member by member.
inline void ConstructCopy(SetValue_s0_48_4c_110_111_112* self, const SetValue_s0_48_4c_110_111_112* other)
{
    BSFixedString_ctor(&self->field00, &other->field00);
    self->field08 = other->field08;
    self->field0C = other->field0C;
    self->field10 = other->field10;
    self->field11 = other->field11;
    self->field12 = other->field12;
}

// src: reasoned name. An optional value with its flag at +0x18.
struct Optional_SetValue_s0_48_4c_110_111_112 {
    SetValue_s0_48_4c_110_111_112 value;  // 00
    bool present;  // 18
};

// src: reasoned name (one instance of an optional template, written out). Assigns the value member by member when
// one is held; otherwise constructs it member by member and marks it held.
void BSTOptional_SetValue(Optional_SetValue_s0_48_4c_110_111_112* optional, const SetValue_s0_48_4c_110_111_112* value)
{
    if (optional->present) {
        BSFixedString_op_assign(&optional->value.field00, &value->field00);
        optional->value.field08 = value->field08;
        optional->value.field0C = value->field0C;
        optional->value.field10 = value->field10;
        optional->value.field11 = value->field11;
        optional->value.field12 = value->field12;
    } else {
        ConstructCopy(&optional->value, value);
        optional->present = true;
    }
}
}   // namespace f4m_140a2dc30

// @f4 0x140a2dca0
// BSTEventSource<HUDEnemyHealthDisplayEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a2dcb0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a2dcb0

// @f4 0x142a79ac0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a79ad0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a79ad0

// @f4 0x142a79af0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a79b00 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a79b00

// @f4 0x142a79b00
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a79b10 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a79b10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a79b10

// @f4 0x142a79b50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a79b60 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a79b60

// @f4 0x142a79b60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a79b70 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a79b70

// @f4 0x142a79b70
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a79b80 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a79b80

// @f4 0x142bc8860
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8870 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc8870() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc8870

// @f4 0x142bc88c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc88d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc88d0

// @f4 0x142bc88d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc88e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc88e0
