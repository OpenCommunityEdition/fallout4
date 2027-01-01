#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "Setting.h"
#include <memory>

// @f4 0x14126c0f0
// <lambda_0bb04cb04a9f0aae6436d596863b386e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14126c100 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0bb04cb0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126c100

// @f4 0x14126c170
// <lambda_85d4e4bca0e27a66243fd48bab281630>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14126c180 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_85d4e4bc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126c180

// @f4 0x14126c200
// <lambda_60169c075c076066988aec112395afbe>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14126c210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_60169c07_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14126c210

// @f4 0x14126c250
// <lambda_60169c075c076066988aec112395afbe>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14126c260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_60169c07(ManagedObject* const& object)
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
}   // namespace f4m_14126c260

// @f4 0x14126c2d0
// <lambda_861c666c72d764cd29243960c4bffe76>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14126c2e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_861c666c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14126c2e0

// @f4 0x14126c2f0
// <lambda_861c666c72d764cd29243960c4bffe76>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14126c300 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_861c666c(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14126c300

// @f4 0x14126c330
// BSTGlobalEvent::Notify<ShowingDialogueSpeechChallengeAnim>   bstglobalevent.h:86
namespace f4m_14126c340 {
struct Manager14126c340 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source14126c340 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager14126c340* DAT_145a65388;
extern Source14126c340* DAT_1458cec18;
extern char DAT_145a654f0[];
Manager14126c340* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager14126c340* manager = DAT_145a65388;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a654f0, DAT_1458cec18->data);
        DAT_145a65388 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_14126c340

// @f4 0x14126c380
// BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >   bstglobalevent.h:58
namespace f4m_14126c390 {
struct LazyTableKeyHolder {
    uint8_t header[0x10];
    uint8_t key[0x10];
};

struct LazyTableEntry {
    uint8_t header[0x10];
    uint8_t data[0x10];
};

extern LazyTableEntry* DAT_145a65390;   // cached result of the lookup
extern LazyTableKeyHolder* DAT_1458cec18;
extern uint8_t DAT_145a65560[];             // the table searched
LazyTableEntry* BSTGlobalEvent_EventSource_ctor_2(void* table, void* key);
void* BSTEventSource_RegisterSink(void* data, void* argument);

// src: reasoned name (resolves and caches a table entry on first use, then forwards to it)
void* ForwardToCachedEntry(void* argument)
{
    LazyTableEntry* entry = DAT_145a65390;
    if (!entry) {
        entry = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65560, DAT_1458cec18->key);
        DAT_145a65390 = entry;
    }
    return BSTEventSource_RegisterSink(entry->data, argument);
}
}   // namespace f4m_14126c390

// @f4 0x14126c4a0
// TMenuFactory<DialogueMenu,&g_pDialogueMenuNameA>::TMenuFactory<DialogueMenu,&g_pDialogueMenuNameA>   tmenufactory.h:39
namespace f4m_14126c4b0 {
extern unsigned char g_pDialogueMenuNameA_f[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void TMenuFactory_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_ctor(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = UI_ctor(DAT_145a66dd0);
    }
    UI_RegisterMenu(DAT_1458d0898, g_pDialogueMenuNameA_f, TMenuFactory_CreateMenu, object2);
    return object;
}
}   // namespace f4m_14126c4b0

// @f4 0x14126c550
// BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::~BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>   bstvalueevent.h:343
namespace f4m_14126c560 {
extern "C" void* DAT_142d86bb0[];
extern "C" void* DAT_142d86b98[];
extern "C" uint8_t* DAT_145a65390;
extern "C" void BSTEventSource_UnregisterSink(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct AutoSpinLock_14126c560 {
    BSSpinLock* lock;
    AutoSpinLock_14126c560(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock_14126c560() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_14126c560 {
    uint8_t val;
    ~FlagWrap_14126c560() {
        if (val) val = 0;
    }
};

struct EventSink_14126c560 {
    void* vtbl;
    ~EventSink_14126c560() {
        vtbl = DAT_142d86b98;
    }
};

struct EventSource_14126c560 : EventSink_14126c560 {
    uint8_t pad08[0x1];
    FlagWrap_14126c560 flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource_14126c560();
};

// Unregisters and clears the VShowingDialogueSpeechChallengeAnim value event source under spin-lock.
// src: reasoned name
EventSource_14126c560::~EventSource_14126c560()
{
    vtbl = DAT_142d86bb0;
    if (DAT_145a65390) {
        BSTEventSource_UnregisterSink(DAT_145a65390 + 0x10, this);
    }
    {
        AutoSpinLock_14126c560 guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_BroadcastEvent(this);
    }
}
}   // namespace f4m_14126c560

// @f4 0x14126c630
// BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >::`scalar deleting destructor'
namespace f4m_14126c640 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ShowingDialogueSpeechChallengeAnim;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VShowingDialogueSpeechChallengeAnim@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14126c640

// @f4 0x14126c680
// BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::`scalar deleting destructor'
namespace f4m_14126c690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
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
}   // namespace f4m_14126c690

// @f4 0x14126c6e0
// DialogueMenu::`scalar deleting destructor'
namespace f4m_14126c6f0 {
extern "C" void DialogueMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *DialogueMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::DialogueMenu_scalar_deleting_destructor(unsigned int flag)
{
    DialogueMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_14126c6f0

// @f4 0x14126c720
// BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_14126c730 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a65388;
extern char DAT_145a654f0;
extern char* DAT_1458cec18;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ctor(void* table, char* name);
void BSTEventSource_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a65388)
            DAT_145a65388 = BSTGlobalEvent_EventSource_ctor(&DAT_145a654f0, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify(&DAT_145a65388->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a65388)
            DAT_145a65388 = BSTGlobalEvent_EventSource_ctor(&DAT_145a654f0, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify(&DAT_145a65388->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_14126c730

// @f4 0x14126c8d0
// BSTEventSource<ShowingDialogueSpeechChallengeAnim>::Notify   bstevent.h:207
namespace f4m_14126c8e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14126c8e0Functor {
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
        Unknown14126c8e0Functor functor;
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

class UnknownEvent14126c8e0;
class Unknown14126c8e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14126c8e0 {
public:
    virtual ~UnknownSink14126c8e0();
    virtual int ProcessEvent(const UnknownEvent14126c8e0* event, Unknown14126c8e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14126c8e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14126c8e0*> sinks;
    BSTArray<UnknownSink14126c8e0*> pendingRegisters;
    BSTArray<UnknownSink14126c8e0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent14126c8e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14126c8e0::BSTEventSource_Notify(const UnknownEvent14126c8e0* event)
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
}   // namespace f4m_14126c8e0

// @f4 0x14126cc70
// UserEvents::QMultiActivateA   usereventdefines.h:137
namespace f4m_14126cc80 {
extern int DAT_145adb618;
extern unsigned char DAT_145adb610[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateA_2_destroy_MultiActivateAStr();

void* UserEvents_QMultiActivateA()
{
    if ((DAT_145adb618 & 1) == 0)
    {
        DAT_145adb618 = DAT_145adb618 | 1;
        BSFixedString_ctor(DAT_145adb610, "MultiActivateA");
        atexit_f(QMultiActivateA_2_destroy_MultiActivateAStr);
    }
    return DAT_145adb610;
}
}   // namespace f4m_14126cc80

// @f4 0x14126ccd0
// UserEvents::QMultiActivateB   usereventdefines.h:138
namespace f4m_14126cce0 {
extern int DAT_145adb628;
extern unsigned char DAT_145adb620[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateB_2_destroy_MultiActivateBStr();

void* UserEvents_QMultiActivateB()
{
    if ((DAT_145adb628 & 1) == 0)
    {
        DAT_145adb628 = DAT_145adb628 | 1;
        BSFixedString_ctor(DAT_145adb620, "MultiActivateB");
        atexit_f(QMultiActivateB_2_destroy_MultiActivateBStr);
    }
    return DAT_145adb620;
}
}   // namespace f4m_14126cce0

// @f4 0x14126cd30
// UserEvents::QMultiActivateX   usereventdefines.h:139
namespace f4m_14126cd40 {
extern int DAT_145adb638;
extern unsigned char DAT_145adb630[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateX_2_destroy_MultiActivateXStr();

void* UserEvents_QMultiActivateX()
{
    if ((DAT_145adb638 & 1) == 0)
    {
        DAT_145adb638 = DAT_145adb638 | 1;
        BSFixedString_ctor(DAT_145adb630, "MultiActivateX");
        atexit_f(QMultiActivateX_2_destroy_MultiActivateXStr);
    }
    return DAT_145adb630;
}
}   // namespace f4m_14126cd40

// @f4 0x14126cd90
// UserEvents::QMultiActivateY   usereventdefines.h:140
namespace f4m_14126cda0 {
extern int DAT_145adb648;
extern unsigned char DAT_145adb640[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateY_2_destroy_MultiActivateYStr();

void* UserEvents_QMultiActivateY()
{
    if ((DAT_145adb648 & 1) == 0)
    {
        DAT_145adb648 = DAT_145adb648 | 1;
        BSFixedString_ctor(DAT_145adb640, "MultiActivateY");
        atexit_f(QMultiActivateY_2_destroy_MultiActivateYStr);
    }
    return DAT_145adb640;
}
}   // namespace f4m_14126cda0

// @f4 0x14126cdf0
// BSTEventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >::RegisterSink   bstevent.h:131
namespace f4m_14126ce00 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_14126ce00

// @f4 0x14126cfa0
// BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::SetValue   bstvalueevent.h:367
namespace f4m_14126cfb0 {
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

// src: reasoned name. BSTValueEventSource<Event> for a one-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields1 {
    void* vtable;      // 00
    uint8_t value;     // 08
    bool present;      // 09
    char pad0A[2];     // 0A
    BSSpinLock lock;   // 0C
};

void BSTValueEventSource_BroadcastEvent(ValueSourceFields1* source) throw();  // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value (marking it held) and sends it to the sinks.
void BSTValueEventSource_SetValue(ValueSourceFields1* source, const uint8_t* value)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *value;
    } else {
        source->value = *value;
        source->present = true;
    }
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_14126cfb0

// @f4 0x14126d0d0
// BSTEventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >::UnregisterSink   bstevent.h:166
namespace f4m_14126d0e0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_14126d0e0
