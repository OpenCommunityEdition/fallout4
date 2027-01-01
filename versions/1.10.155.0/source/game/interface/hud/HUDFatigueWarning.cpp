#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <atomic>

// @f4 0x140a34b70
// HUDFatigueWarning::UpdateDisplayObject   hudfatiguewarning.cpp:45
namespace f4m_140a34b80 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);
extern "C" void HUDComponentBase_UpdateDisplayObject(void* self);
extern "C" void HUDComponentBase_EnableWidgetDisplayMS(void* self, uint32_t time);
extern "C" uint32_t DAT_143762e78;

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the lock for the length of the enclosing scope.  src: reasoned name
struct ScopedLock {
    explicit ScopedLock(BSSpinLock* lock) : m_pLock(lock) { BSSpinLock_Lock(lock, 0); }
    ~ScopedLock() throw() { if (m_pLock) Unlock(m_pLock); }
    BSSpinLock* m_pLock;
};

// The three state bytes: the value, the enable flag and the pending change.
// src: reasoned name
struct FlagSet {
    uint8_t m_bValue;    // 0x00
    uint8_t m_bEnabled;  // 0x01
    uint8_t m_bPending;  // 0x02
    uint8_t m_pad;       // 0x03
};

// The animation state block the flags and the lock live in.  src: reasoned name
struct AnimationState {
    uint8_t m_pad000[0x260];
    FlagSet m_flags;        // 0x260
    BSSpinLock m_lock;      // 0x264
};

// Applies the pending state change under the lock and restarts the timer.
// src: reasoned name
void HUDFatigueWarning_UpdateDisplayObject(AnimationState* self)
{
    uint8_t saved[3];
    {
        ScopedLock guard(&self->m_lock);
        // The flag block is also written and read as plain bytes.
        uint8_t* flags = (uint8_t*)&self->m_flags;
        if (self->m_flags.m_bEnabled)
            saved[0] = self->m_flags.m_bValue;
        saved[2] = flags[2];
        flags[2] = 0;
        if (self->m_flags.m_bEnabled)
            self->m_flags.m_bEnabled = 0;
    }

    if (saved[2] != 0 && saved[0] != 0)
        HUDComponentBase_EnableWidgetDisplayMS(self, DAT_143762e78);

    HUDComponentBase_UpdateDisplayObject(self);
}
}   // namespace f4m_140a34b80

// @f4 0x140a34c20
// HUDFatigueWarning::CanBeVisible   hudfatiguewarning.cpp:62
namespace f4m_140a34c30 {
// Holds a spin lock for the lifetime of a scope.
struct BSAutoLock {
    BSAutoLock(BSSpinLock& arLock) : pLock(&arLock) { arLock.Lock(); }
    ~BSAutoLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }

    BSSpinLock* pLock;
};

class HUDComponentBase {
public:
    virtual bool CanBeVisible() const;

    bool Impl_IsVisible();
};

class HUDFatigueWarning : public HUDComponentBase {
private:
    virtual bool CanBeVisible() const;
    __forceinline bool IsWarningShown() const {
        BSAutoLock lock(kLock);
        bool bShown = false;
        if (bWarningActive) {
            bShown = eWarningState == 1;
        }
        return bShown;
    }

    uint8_t ucPad08[0x270];
    uint8_t eWarningState;      // +0x278
    bool bWarningActive;        // +0x279
    mutable BSSpinLock kLock;   // +0x27c
};

// src: PC_PDB_2019 0x140a34c30
bool HUDFatigueWarning::CanBeVisible() const {
    return const_cast<HUDFatigueWarning*>(this)->Impl_IsVisible() && !IsWarningShown();
}
}   // namespace f4m_140a34c30

// @f4 0x140a34cc0
// <lambda_d7100306b232f44b9bffcbc885bbd6f7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a34cd0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d7100306_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a34cd0

// @f4 0x140a34d40
// <lambda_b72ab3b81f838b959eef855ef15d9702>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a34d50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b72ab3b8_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a34d50

// @f4 0x140a34dd0
// <lambda_fd22ce1c190e6945c599b373c24ed1ef>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a34de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fd22ce1c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a34de0

// @f4 0x140a34e20
// <lambda_fd22ce1c190e6945c599b373c24ed1ef>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a34e30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fd22ce1c(ManagedObject* const& object)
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
}   // namespace f4m_140a34e30

// @f4 0x140a34ea0
// <lambda_410b7ab8ef07810e683e481cc44bce00>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a34eb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_410b7ab8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a34eb0

// @f4 0x140a34ec0
// <lambda_410b7ab8ef07810e683e481cc44bce00>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a34ed0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_410b7ab8(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a34ed0

// @f4 0x140a34f70
// Find<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTEventSink<BSTValueRequestEvent<DisplayFati   bstarrayalg.h:197
namespace f4m_140a34f80 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a34f80

// @f4 0x140a34fc0
// Find<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *>   bstarrayalg.h:220
namespace f4m_140a34fd0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a34fd0

// @f4 0x140a35010
// Find<BSTEventSink<DisplayFatigueWarningEvent> *,ArrayEqualFunctor<BSTEventSink<DisplayFatigueWarningEvent> *,BSTEventSink<DisplayFatigueWarningEvent> *>,BSTArrayHeapAllocator,BSTEventSink<DisplayFatig   bstarrayalg.h:197
namespace f4m_140a35020 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a35020

// @f4 0x140a35060
// Find<BSTEventSink<DisplayFatigueWarningEvent> *,BSTArrayHeapAllocator,BSTEventSink<DisplayFatigueWarningEvent> *>   bstarrayalg.h:220
namespace f4m_140a35070 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a35070

// @f4 0x140a350b0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a350c0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a613b0;   // the static object
extern LazyResult* DAT_145a61338;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a61338) {
        DAT_145a61338 = BSTGlobalEvent_EventSource_ctor(&DAT_145a613b0, argument);
    }
}
}   // namespace f4m_140a350c0

// @f4 0x140a350e0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a350f0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61340;   // the static object
extern LazyResult* DAT_145a61330;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a61330) {
        DAT_145a61330 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a61340, argument);
    }
}
}   // namespace f4m_140a350f0

// @f4 0x140a35110
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFa   bstsingleton.h:111
namespace f4m_140a35120 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a613b0;   // the static object
extern LazyResult* DAT_145a61338;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a61338) {
        DAT_145a61338 = BSTGlobalEvent_EventSource_ctor(&DAT_145a613b0, argument);
    }
}
}   // namespace f4m_140a35120

// @f4 0x140a35140
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent> > > >::InitSDM<BSTGlobalE   bstsingleton.h:111
namespace f4m_140a35150 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61340;   // the static object
extern LazyResult* DAT_145a61330;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a61330) {
        DAT_145a61330 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a61340, argument);
    }
}
}   // namespace f4m_140a35150

// @f4 0x140a35170
// IsInArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTEventSink<BSTValueRequestEvent<Displa   bstarrayalg.h:305
namespace f4m_140a35180 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_f(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a35180

// @f4 0x140a351d0
// IsInArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *>   bstarrayalg.h:310
namespace f4m_140a351e0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_2(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a351e0

// @f4 0x140a35230
// IsInArray<BSTEventSink<DisplayFatigueWarningEvent> *,ArrayEqualFunctor<BSTEventSink<DisplayFatigueWarningEvent> *,BSTEventSink<DisplayFatigueWarningEvent> *>,BSTArrayHeapAllocator,BSTEventSink<Display   bstarrayalg.h:305
namespace f4m_140a35240 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_3(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a35240

// @f4 0x140a35290
// IsInArray<BSTEventSink<DisplayFatigueWarningEvent> *,BSTArrayHeapAllocator,BSTEventSink<DisplayFatigueWarningEvent> *>   bstarrayalg.h:310
namespace f4m_140a352a0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_4(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a352a0

// @f4 0x140a352f0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<DisplayFatigueWarningEvent> >   bstglobalevent.h:86
namespace f4m_140a35300 {
struct Manager140a35300 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a35300 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a35300* DAT_145a61338;
extern Source140a35300* DAT_1458cec18;
extern char DAT_145a613b0[];
Manager140a35300* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140a35300* manager = DAT_145a61338;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a613b0, DAT_1458cec18->data);
        DAT_145a61338 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140a35300

// @f4 0x140a353b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a353c0 {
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
}   // namespace f4m_140a353c0

// @f4 0x140a353d0
// BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a353e0 {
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
}   // namespace f4m_140a353e0

// @f4 0x140a35420
// BSTEventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >::BSTEventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >   bstevent.h:126
namespace f4m_140a35430 {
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
struct LockedLists140A35430 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A35430();
};

// Starts unlocked with empty lists.
LockedLists140A35430::LockedLists140A35430() : flag(false)
{
}
}   // namespace f4m_140a35430

// @f4 0x140a35490
// BSTEventSource<DisplayFatigueWarningEvent>::BSTEventSource<DisplayFatigueWarningEvent>   bstevent.h:126
namespace f4m_140a354a0 {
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
struct LockedLists140A354A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A354A0();
};

// Starts unlocked with empty lists.
LockedLists140A354A0::LockedLists140A354A0() : flag(false)
{
}
}   // namespace f4m_140a354a0

// @f4 0x140a355e0
// BSTValueEventSink<DisplayFatigueWarningEvent>::BSTValueEventSink<DisplayFatigueWarningEvent>   bstvalueevent.h:192
namespace f4m_140a355f0 {
// Value event DisplayFatigueWarningEvent.  src: RTTI
class DisplayFatigueWarningEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a61330;
extern GlobalEventSourceHolder* DAT_145a61338;
extern char DAT_145a61340[];
extern char DAT_145a613b0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_2(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor(void* buffer, void* manager);
void BSTEventSource_RegisterSink(void* source, BSTEventSink<DisplayFatigueWarningEvent>* sink);
void BSTEventSource_Notify(void* source, BSTValueRequestEvent<DisplayFatigueWarningEvent>* event);

template <>
BSTValueEventSink<DisplayFatigueWarningEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a61330;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_2(DAT_145a61340, DAT_1458cec18 + 0x10);
        DAT_145a61330 = holder;
    }
    BSTEventSource_RegisterSink(holder->source, this);

    BSTValueRequestEvent<DisplayFatigueWarningEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a61338;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor(DAT_145a613b0, DAT_1458cec18 + 0x10);
        DAT_145a61338 = requestHolder;
    }
    BSTEventSource_Notify(requestHolder->source, &request);
}
}   // namespace f4m_140a355f0

// @f4 0x140a35830
// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a35840 {
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent;  // BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a35840

// @f4 0x140a35870
// BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a35880 {
struct BSTEventSinkDisplayFatigueWarningEvent;  // BSTEventSink<DisplayFatigueWarningEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DisplayFatigueWarningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDisplayFatigueWarningEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a35880

// @f4 0x140a358e0
// BSTEventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >::~BSTEventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >
namespace f4m_140a358f0 {
void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* storage);
void BSTArrayBase_dtor(BSTArrayBase* count);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* storage);

struct Array
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;

    void Release()
    {
        if (storage.data)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            count.size = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct ArraySet
{
    const void* dispatch;
    Array primary;
    Array secondary;
    Array tertiary;

    void BSTEventSource_dtor();
};

void ArraySet::BSTEventSource_dtor()
{
    tertiary.Release();
    secondary.Release();
    primary.Release();
}
}   // namespace f4m_140a358f0

// @f4 0x140a35980
// BSTEventSource<DisplayFatigueWarningEvent>::~BSTEventSource<DisplayFatigueWarningEvent>
namespace f4m_140a35990 {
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
}   // namespace f4m_140a35990

// @f4 0x140a35a80
// BSTValueEventSink<DisplayFatigueWarningEvent>::~BSTValueEventSink<DisplayFatigueWarningEvent>   bstvalueevent.h:201
namespace f4m_140a35a90 {
// BSTValueEventSink<DisplayFatigueWarningEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_DisplayFatigueWarningEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<DisplayFatigueWarningEvent> and of its base BSTEventSink<DisplayFatigueWarningEvent> (src: RTTI)
extern const void* const DAT_142d15a78[];
extern const void* const DAT_142d15a60[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a61330;
// BSTEventSource<DisplayFatigueWarningEvent>::UnregisterSink
void BSTEventSource_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<DisplayFatigueWarningEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_DisplayFatigueWarningEvent(BSTValueEventSink_DisplayFatigueWarningEvent* sink)
{
    sink->vtable = DAT_142d15a78;
    if (DAT_145a61330) {
        BSTEventSource_UnregisterSink(DAT_145a61330 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d15a60;
}
}   // namespace f4m_140a35a90

// @f4 0x140a35ad0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >::~EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >
namespace f4m_140a35ae0 {
struct RegisteredObject140a35ae0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61338;

void BSTGlobalEvent_EventSource_dtor(RegisteredObject140a35ae0* self)
{
    BSTEventSource_dtor(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61338 = nullptr;
}
}   // namespace f4m_140a35ae0

// @f4 0x140a35b00
// BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>::~EventSource<DisplayFatigueWarningEvent>
namespace f4m_140a35b10 {
struct RegisteredObject140a35b10 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61330;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject140a35b10* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61330 = nullptr;
}
}   // namespace f4m_140a35b10

// @f4 0x140a35c90
// BSTEventSink<DisplayFatigueWarningEvent>::`scalar deleting destructor'
namespace f4m_140a35ca0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class DisplayFatigueWarningEvent;

// src: RTTI (BSTEventSink<DisplayFatigueWarningEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<DisplayFatigueWarningEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a35ca0

// @f4 0x140a35ce0
// BSTValueEventSink<DisplayFatigueWarningEvent>::`scalar deleting destructor'
namespace f4m_140a35cf0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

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

// src: RTTI (DisplayFatigueWarningEvent): the event; its value is one byte.
class DisplayFatigueWarningEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<DisplayFatigueWarningEvent>* DAT_145a61330;  // the event's value source

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<DisplayFatigueWarningEvent>::~BSTValueEventSink()
{
    if (DAT_145a61330) {
        BSTEventSource_UnregisterSink(DAT_145a61330->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<DisplayFatigueWarningEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<DisplayFatigueWarningEvent>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<DisplayFatigueWarningEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<DisplayFatigueWarningEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a35cf0

// @f4 0x140a35d70
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >::`scalar deleting destructor'
namespace f4m_140a35d80 {
extern void* DAT_145a61338;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventDisplayFatigueWarningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventDisplayFatigueWarningEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61338 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a35d80

// @f4 0x140a35de0
// BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>::`scalar deleting destructor'
namespace f4m_140a35df0 {
extern void* DAT_145a61330;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfDisplayFatigueWarningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfDisplayFatigueWarningEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61330 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a35df0

// @f4 0x140a35e50
// HUDFatigueWarning::`scalar deleting destructor'
namespace f4m_140a35e60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDFatigueWarning_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDFatigueWarning_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDFatigueWarning_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a35e60

// @f4 0x140a35eb0
// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a35ec0 {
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
}   // namespace f4m_140a35ec0

// @f4 0x140a35f10
// BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a35f20 {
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
}   // namespace f4m_140a35f20

// @f4 0x140a35f70
// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a35f80 {
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent;  // BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent*));
}
}   // namespace f4m_140a35f80

// @f4 0x140a35fb0
// BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a35fc0 {
struct BSTEventSinkDisplayFatigueWarningEvent;  // BSTEventSink<DisplayFatigueWarningEvent>

// BSTArray<BSTEventSink<DisplayFatigueWarningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDisplayFatigueWarningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDisplayFatigueWarningEvent*));
}
}   // namespace f4m_140a35fc0

// @f4 0x140a35ff0
// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a36000 {
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent;  // BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a36000

// @f4 0x140a36020
// BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a36030 {
struct BSTEventSinkDisplayFatigueWarningEvent;  // BSTEventSink<DisplayFatigueWarningEvent>

// BSTArray<BSTEventSink<DisplayFatigueWarningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDisplayFatigueWarningEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a36030

// @f4 0x140a36050
// BSTValueEventSink<DisplayFatigueWarningEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a36060 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink_140a36060<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink_140a36060 {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink_140a36060::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    BSSpinLock_Lock(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a36060

// @f4 0x140a36130
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a36140 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent* g_145a61338;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEventSingleton::KillSDM()
{
    if (g_145a61338) {
        g_145a61338->~BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent();
        g_145a61338 = nullptr;
    }
}
}   // namespace f4m_140a36140

// @f4 0x140a36160
// BSTSingletonSDM<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a36170 {
// BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent();
};

extern BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent* g_145a61330;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceDisplayFatigueWarningEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceDisplayFatigueWarningEventSingleton::KillSDM()
{
    if (g_145a61330) {
        g_145a61330->~BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent();
        g_145a61330 = nullptr;
    }
}
}   // namespace f4m_140a36170

// @f4 0x140a36190
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFa   bstsingleton.h:128
namespace f4m_140a361a0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent* g_145a61338;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEventSDMBase::KillSDM()
{
    if (g_145a61338) {
        g_145a61338->~BSTGlobalEvent_EventSourceBSTValueRequestEventDisplayFatigueWarningEvent();
        g_145a61338 = nullptr;
    }
}
}   // namespace f4m_140a361a0

// @f4 0x140a361c0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a361d0 {
// BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent();
};

extern BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent* g_145a61330;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>>>>
struct BSTGlobalEvent_EventSourceDisplayFatigueWarningEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceDisplayFatigueWarningEventSDMBase::KillSDM()
{
    if (g_145a61330) {
        g_145a61330->~BSTGlobalEvent_EventSourceDisplayFatigueWarningEvent();
        g_145a61330 = nullptr;
    }
}
}   // namespace f4m_140a361d0

// @f4 0x140a361f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a36200 {
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent;  // BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent*));
}
}   // namespace f4m_140a36200

// @f4 0x140a36220
// BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a36230 {
struct BSTEventSinkDisplayFatigueWarningEvent;  // BSTEventSink<DisplayFatigueWarningEvent>

// BSTArray<BSTEventSink<DisplayFatigueWarningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDisplayFatigueWarningEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDisplayFatigueWarningEvent*));
}
}   // namespace f4m_140a36230

// @f4 0x140a36250
// BSTEventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >::Notify   bstevent.h:207
namespace f4m_140a36260 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a36260Functor {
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
        Unknown140a36260Functor functor;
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

class UnknownEvent140a36260;
class Unknown140a36260;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a36260 {
public:
    virtual ~UnknownSink140a36260();
    virtual int ProcessEvent(const UnknownEvent140a36260* event, Unknown140a36260* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a36260 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a36260*> sinks;
    BSTArray<UnknownSink140a36260*> pendingRegisters;
    BSTArray<UnknownSink140a36260*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a36260* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a36260::BSTEventSource_Notify(const UnknownEvent140a36260* event)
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
}   // namespace f4m_140a36260

// @f4 0x140a36550
// BSTValueEventSink<DisplayFatigueWarningEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a36560 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (DisplayFatigueWarningEvent): the event; its value is one byte.
class DisplayFatigueWarningEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<DisplayFatigueWarningEvent>, called from its ProcessEvent at 0x140a36600). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived(ValueEventSinkFields<DisplayFatigueWarningEvent>* sink, const OptionalEventValue<DisplayFatigueWarningEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a36560

// @f4 0x140a365f0
// BSTValueEventSink<DisplayFatigueWarningEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a36600 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a36600

// @f4 0x140a36600
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DisplayFatigueWarningEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a36610 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a61338;
void BSTEventSource_UnregisterSink_2(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent(void* source, void*, void* target) {
    BSTEventSource_UnregisterSink_2(target, source);
    if (DAT_145a61338) {
        DAT_145a61338->Destroy(false);
        DAT_145a61338 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a36610

// @f4 0x140a36640
// BSTGlobalEvent::EventSource<DisplayFatigueWarningEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a36650 {
struct GlobalEvents
{
    virtual ~GlobalEvents();
};

struct EventSource;
struct FatigueWarningEvent;

extern GlobalEvents* DAT_145a61330;

void BSTEventSource_UnregisterSink_2(EventSource* source, GlobalEvents* sink);

uint32_t BSTGlobalEvent_EventSource_ProcessEvent_2(GlobalEvents* sink, const FatigueWarningEvent*, EventSource* source)
{
    BSTEventSource_UnregisterSink_2(source, sink);
    if (DAT_145a61330)
    {
        DAT_145a61330->~GlobalEvents();
        DAT_145a61330 = 0;
    }
    return 0;
}
}   // namespace f4m_140a36650

// @f4 0x140a36740
// BSTEventSource<DisplayFatigueWarningEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a36750 {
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
}   // namespace f4m_140a36750

// @f4 0x140a368f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a36900 {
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
}   // namespace f4m_140a36900

// @f4 0x140a36950
// BSTArray<BSTEventSink<DisplayFatigueWarningEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a36960 {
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
}   // namespace f4m_140a36960

// @f4 0x140a369b0
// BSTEventSource<DisplayFatigueWarningEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a369c0 {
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
}   // namespace f4m_140a369c0

// @f4 0x142a7a310
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a7a320 {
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
}   // namespace f4m_142a7a320

// @f4 0x142a7a340
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a7a350 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a7a350

// @f4 0x142a7a350
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a7a360 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7a360()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a7a360

// @f4 0x142a7a3a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a7a3b0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a7a3b0

// @f4 0x142a7a3b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a7a3c0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a7a3c0

// @f4 0x142a7a3c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a7a3d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a7a3d0

// @f4 0x142bc8c40
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8c50 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc8c50

// @f4 0x142bc8ca0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc8cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc8cb0

// @f4 0x142bc8cb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc8cc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc8cc0
