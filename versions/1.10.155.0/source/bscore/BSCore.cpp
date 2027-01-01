#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x141b1afb0
// BSCore::InitSDM   bscore.cpp:19
namespace f4m_141b1afc0 {
extern unsigned char bCoreInitialized;
extern unsigned char DAT_145b5bc60[];
extern void* DAT_1458cec18;
void* BSTGlobalEvent_ctor(void*);

void BSCore_InitSDM()
{
    if (bCoreInitialized == 0)
    {
        bCoreInitialized = 1;
        if (DAT_1458cec18 == 0)
        {
            DAT_1458cec18 = BSTGlobalEvent_ctor(DAT_145b5bc60);
        }
    }
}
}   // namespace f4m_141b1afc0

// @f4 0x141b1aff0
// BSCore::KillSDM   bscore.cpp:31
namespace f4m_141b1b000 {
class Heap_1458cec18 {
public:
    virtual void Slot00(unsigned int flags);
};

extern Heap_1458cec18* DAT_1458cec18;
extern bool bCoreInitialized;

// src: reasoned; destroys the global heap (slot 0 with 0) and clears it, once it was created. Name unknown.
void BSCore_KillSDM()
{
    if (bCoreInitialized) {
        if (DAT_1458cec18) {
            DAT_1458cec18->Slot00(0);
            DAT_1458cec18 = 0;
        }
        bCoreInitialized = false;
    }
}
}   // namespace f4m_141b1b000

// @f4 0x141b1b030
// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141b1b040 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b1b040

// @f4 0x141b1b070
// BSTEventSource<BSTGlobalEvent::KillSDMEvent>::BSTEventSource<BSTGlobalEvent::KillSDMEvent>   bstevent.h:126
namespace f4m_141b1b080 {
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
struct LockedLists141B1B080 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B1B080();
};

// Starts unlocked with empty lists.
LockedLists141B1B080::LockedLists141B1B080() : flag(false)
{
}
}   // namespace f4m_141b1b080

// @f4 0x141b1b150
// BSTGlobalEvent::BSTGlobalEvent
namespace f4m_141b1b160 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }

    uint64_t unknown00;
};

class BSTGlobalEvent;
// The one BSTGlobalEvent.  src: reasoned (.data)
extern BSTGlobalEvent* DAT_1458cec18;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTEventSourceData {
    BSTEventSourceData() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// Keeps the event sources that anyone can reach.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, &DAT_1458cec18> {
public:
    BSTGlobalEvent();

    virtual ~BSTGlobalEvent();
    BSTEventSourceData sources;
};

// src: modding community (Buffout 4 PDB)
BSTGlobalEvent::BSTGlobalEvent()
{
}
}   // namespace f4m_141b1b160

// @f4 0x141b1b1e0
// BSTGlobalEvent::KillSDMEventSource::KillSDMEventSource
namespace f4m_141b1b1f0 {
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
struct LockedLists141B1B1F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B1B1F0();
};

// Starts unlocked with empty lists.
LockedLists141B1B1F0::LockedLists141B1B1F0() : flag(false)
{
}
}   // namespace f4m_141b1b1f0

// @f4 0x141b1b250
// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b1b260 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b1b260

// @f4 0x141b1b2b0
// BSTEventSource<BSTGlobalEvent::KillSDMEvent>::~BSTEventSource<BSTGlobalEvent::KillSDMEvent>
namespace f4m_141b1b2c0 {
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
}   // namespace f4m_141b1b2c0

// @f4 0x141b1b380
// BSTGlobalEvent::~BSTGlobalEvent   bstglobalevent.h:48
namespace f4m_141b1b390 {
extern void* DAT_142e0b348[]; // ??_7BSTGlobalEvent@@6B@
extern void* DAT_1458cec18; // the singleton

// A flag passed by address.
struct Flag_141b1b390
{
    bool value;
};

void BSTEventSource_Notify(void* sinks, Flag_141b1b390* flag);
void BSTEventSource_dtor(void* sinks);

// src: RTTI
struct BSTGlobalEvent_141b1b390
{
    void BSTGlobalEvent_dtor(); // destructor

    void**  vtable; // 0x00
    void*   unk08;
    uint8_t sinks[8]; // 0x10
};

void BSTGlobalEvent_141b1b390::BSTGlobalEvent_dtor()
{
    vtable = DAT_142e0b348;
    Flag_141b1b390 flag = Flag_141b1b390();
    BSTEventSource_Notify(sinks, &flag);
    BSTEventSource_dtor(sinks);
    DAT_1458cec18 = NULL;
}
}   // namespace f4m_141b1b390

// @f4 0x141b1b400
// BSTGlobalEvent::`scalar deleting destructor'
namespace f4m_141b1b410 {
extern const void* const DAT_142e0b348[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void* DAT_1458cec18;

struct KillSDMEvent_141b1b410
{
    uint8_t state;
};

struct EventSource_141b1b410
{
    uint64_t unk00;
};

struct GlobalEvent_141b1b410
{
    const void* const* vtable;
    uint64_t unk08;
    EventSource_141b1b410 source;
};

extern "C" void BSTEventSource_Notify(EventSource_141b1b410* source, const KillSDMEvent_141b1b410* event);
extern "C" void BSTEventSource_dtor(EventSource_141b1b410* source);
extern "C" void MemoryManager_UpdateInitState(char* heap, int* state);
extern "C" void MemoryManager_Deallocate(char* heap, void* object, bool aligned);

// src: PC_PDB_2019 0x141b1b410
GlobalEvent_141b1b410* BSTGlobalEvent_scalar_deleting_destructor(GlobalEvent_141b1b410* event, uint32_t flags)
{
    event->vtable = DAT_142e0b348;

    KillSDMEvent_141b1b410 killEvent = KillSDMEvent_141b1b410();
    BSTEventSource_Notify(&event->source, &killEvent);
    BSTEventSource_dtor(&event->source);

    DAT_1458cec18 = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, event, false);
    }

    return event;
}
}   // namespace f4m_141b1b410

// @f4 0x141b1b490
// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b1b4a0 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b1b4a0

// @f4 0x141b1b4e0
// BSTSingletonSDM<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141b1b4f0 {
extern unsigned char DAT_145b5bc60[];
extern void* DAT_1458cec18;
void* BSTGlobalEvent_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1458cec18 == 0)
    {
        DAT_1458cec18 = BSTGlobalEvent_ctor(DAT_145b5bc60);
    }
}
}   // namespace f4m_141b1b4f0

// @f4 0x141b1b510
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent> > >::InitSDM   bstsingleton.h:101
namespace f4m_141b1b520 {
extern unsigned char DAT_145b5bc60[];
extern void* DAT_1458cec18;
void* BSTGlobalEvent_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1458cec18 == 0)
    {
        DAT_1458cec18 = BSTGlobalEvent_ctor(DAT_145b5bc60);
    }
}
}   // namespace f4m_141b1b520

// @f4 0x141b1b540
// BSTSingletonSDM<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b1b550 {
// BSTGlobalEvent: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent {
public:
    virtual ~BSTGlobalEvent();
};

extern BSTGlobalEvent* g_1458cec18;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEventSDM::KillSDM()
{
    if (g_1458cec18) {
        g_1458cec18->~BSTGlobalEvent();
        g_1458cec18 = nullptr;
    }
}
}   // namespace f4m_141b1b550

// @f4 0x141b1b570
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b1b580 {
// BSTGlobalEvent: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent {
public:
    virtual ~BSTGlobalEvent();
};

extern BSTGlobalEvent* g_1458cec18;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>>>
struct BSTGlobalEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEventSDMBase::KillSDM()
{
    if (g_1458cec18) {
        g_1458cec18->~BSTGlobalEvent();
        g_1458cec18 = nullptr;
    }
}
}   // namespace f4m_141b1b580

// @f4 0x141b1b5a0
// BSTEventSource<BSTGlobalEvent::KillSDMEvent>::Notify   bstevent.h:207
namespace f4m_141b1b5b0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b1b5b0Functor {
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
        Unknown141b1b5b0Functor functor;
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

class UnknownEvent141b1b5b0;
class Unknown141b1b5b0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141b1b5b0 {
public:
    virtual ~UnknownSink141b1b5b0();
    virtual int ProcessEvent(const UnknownEvent141b1b5b0* event, Unknown141b1b5b0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141b1b5b0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141b1b5b0*> sinks;
    BSTArray<UnknownSink141b1b5b0*> pendingRegisters;
    BSTArray<UnknownSink141b1b5b0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent141b1b5b0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141b1b5b0::BSTEventSource_Notify(const UnknownEvent141b1b5b0* event)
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
}   // namespace f4m_141b1b5b0
