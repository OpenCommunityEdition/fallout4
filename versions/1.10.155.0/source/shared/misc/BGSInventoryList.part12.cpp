#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1401ae9a0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::Add<TESBoundObject *,BGSInventoryItem::Stack>   bstarray.inl:641
namespace f4m_1401ae9b0 {
struct InventoryForm;
struct ExtraDataList;
struct InventoryStack
{
    const void* vtable;
    uint32_t references;
    InventoryStack* next;
    ExtraDataList* extraData;
    uint32_t count;
    uint16_t flags;
};

struct InventoryItem
{
    InventoryForm* form;
    InventoryStack* stack;
};

struct InventoryStorage
{
    InventoryItem* entries;
    uint32_t capacity;
};

struct InventoryArray
{
    InventoryStorage storage;
    uint32_t size;
};

struct InventoryAllocation
{
    const void* vtable;
    InventoryStorage* storage;
};

extern const char DAT_142c4a948;
extern const char DAT_142c496c8;

uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, InventoryAllocation* allocation,
                       uint32_t capacity, uint32_t stride);
InventoryStack* BGSInventoryItem_Stack_ctor(InventoryStack* destination, const InventoryStack* source);
void BGSInventoryItem_Stack_dtor(InventoryStack* stack);
InventoryItem* BGSInventoryItem_ctor(InventoryItem* item, InventoryForm* form, InventoryStack* stack);

uint32_t BSTArray_Add_3(InventoryArray* inventory, InventoryForm* form, InventoryStack* stack)
{
    InventoryAllocation allocation = {&DAT_142c4a948, &inventory->storage};
    uint32_t index = BSTArrayBase_AddUninitialized(&inventory->size, &allocation,
                                  inventory->storage.capacity, sizeof(InventoryItem));
    allocation.vtable = &DAT_142c496c8;
    if (index != uint32_t(-1))
    {
        InventoryStack copy;
        InventoryStack* copiedStack = BGSInventoryItem_Stack_ctor(&copy, stack);
        InventoryItem* item = inventory->storage.entries + index;
        if (item)
            BGSInventoryItem_ctor(item, form, copiedStack);
        BGSInventoryItem_Stack_dtor(copiedStack);
    }
    BGSInventoryItem_Stack_dtor(stack);
    return index;
}
}   // namespace f4m_1401ae9b0

// @f4 0x1401aeaf0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *,ExtraDataList *,unsigned int>   bstarray.inl:1380
namespace f4m_1401aeb00 {
void BGSInventoryItem_ctor_2(void* target, void* source, void* context, uint32_t flags);

struct Slot16_1401aeb00
{
    void* unk00;
    void* unk08;
};

struct SlotArrayOwner_1401aeb00
{
    Slot16_1401aeb00* slots;
};

void BSTArray_ConstructItems(SlotArrayOwner_1401aeb00* owner, uint32_t index, uint32_t count, void* source, void* context, uint32_t flags)
{
    Slot16_1401aeb00* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
            BGSInventoryItem_ctor_2(slot, source, context, flags);
        ++slot;
    }
}
}   // namespace f4m_1401aeb00

// @f4 0x1401aeb70
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *,BGSInventoryItem::Stack>   bstarray.inl:1366
namespace f4m_1401aeb80 {
struct InventoryForm;
struct InventoryStack;

struct InventoryItem
{
    InventoryForm* form;
    InventoryStack* stack;
};

struct InventoryArray
{
    InventoryItem* entries;
};

InventoryItem* BGSInventoryItem_ctor(InventoryItem* item, InventoryForm* form, InventoryStack* stack);
void BGSInventoryItem_Stack_dtor(InventoryStack* stack);

void BSTArray_ConstructItems_2(InventoryArray* inventory, uint32_t first, uint32_t count,
                   InventoryForm* form, InventoryStack* stack)
{
    InventoryItem* item = inventory->entries + first;
    if (count)
    {
        size_t remaining = count;
        do
        {
            if (item)
                BGSInventoryItem_ctor(item, form, stack);
            ++item;
        } while (--remaining);
    }
    return BGSInventoryItem_Stack_dtor(stack);
}
}   // namespace f4m_1401aeb80

// @f4 0x1401aebe0
// Find<BSTEventSink<BGSInventoryListEvent::Event> *,ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event> *,BSTEventSink<BGSInventoryListEvent::Event> *>,BSTArrayHeapAllocator,BSTEventSink<BGSInv   bstarrayalg.h:197
namespace f4m_1401aebf0 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event>*, BSTEventSink<BGSInventoryListEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkBGSInventoryListEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkBGSInventoryListEvent_Event* a, const BSTEventSinkBGSInventoryListEvent_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BSTEventSinkBGSInventoryListEvent_EventPtrArray& array, BSTEventSinkBGSInventoryListEvent_Event*& key, uint32_t start, BSTEventSinkBGSInventoryListEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401aebf0

// @f4 0x1401aec30
// Find<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator,BSTEventSink<BGSInventoryListEvent::Event> *>   bstarrayalg.h:220
namespace f4m_1401aec40 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkBGSInventoryListEvent_EventPtrArray& array, BSTEventSinkBGSInventoryListEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401aec40

// @f4 0x1401afaa0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<BGSInventoryList::InventoryWeightFunctor>   bstarray.h:688
namespace f4m_1401afab0 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// class key unknown (no RTTI)
class BGSInventoryItem {
public:
    uint8_t bytes[0x10];
};

namespace BGSInventoryList {
// src: RTTI (class key)
class InventoryWeightFunctor {
public:
    virtual BSContainer::ForEachResult operator()(BGSInventoryItem& item) = 0;
};
}

template <class T, class Allocator>
class BSTArray;

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>
template <>
class BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

// Calls functor on each item until it asks to stop; returns its last answer.  src: modding community (Buffout 4 PDB)
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BGSInventoryList::InventoryWeightFunctor>(BGSInventoryList::InventoryWeightFunctor& functor)
{
    BGSInventoryItem* last = 0;
    BGSInventoryItem* it = 0;
    if (size) {
        it = static_cast<BGSInventoryItem*>(data);
        last = it + size;
    }
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1401afab0

// @f4 0x1401afb10
// BGSInventoryList::ForEach<BGSInventoryList::InventoryWeightFunctor>   bgsinventorylist.h:147
namespace f4m_1401afb20 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401afb20 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1401afb20* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1401afb20* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401afb20 {
    explicit ReadLockGuard1401afb20(ReadWriteLock1401afb20* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1401afb20() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1401afb20* lock;
};

struct Collection1401afb20 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401afb20 lock;  // 78

    void BGSInventoryList_ForEach_16(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_16(void* items, void* argument) throw();

// Run BSTArray_ForEach_16 on the items under the read lock.
void Collection1401afb20::BGSInventoryList_ForEach_16(void* argument)
{
    ReadLockGuard1401afb20 guard(&lock);
    BSTArray_ForEach_16(items, argument);
}
}   // namespace f4m_1401afb20

// @f4 0x1401affb0
// IsInArray<BSTEventSink<BGSInventoryListEvent::Event> *,ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event> *,BSTEventSink<BGSInventoryListEvent::Event> *>,BSTArrayHeapAllocator,BSTEventSink<B   bstarrayalg.h:305
namespace f4m_1401affc0 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event>*, BSTEventSink<BGSInventoryListEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkBGSInventoryListEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkBGSInventoryListEvent_Event* a, const BSTEventSinkBGSInventoryListEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkBGSInventoryListEvent_EventPtrArray& array, BSTEventSinkBGSInventoryListEvent_Event*& key, BSTEventSinkBGSInventoryListEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401affc0

// @f4 0x1401b0010
// IsInArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator,BSTEventSink<BGSInventoryListEvent::Event> *>   bstarrayalg.h:310
namespace f4m_1401b0020 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkBGSInventoryListEvent_EventPtrArray& array, BSTEventSinkBGSInventoryListEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401b0020

// @f4 0x1401b0070
// BSScrapArray<BGSInventoryItem::Stack *>::BSScrapArray<BGSInventoryItem::Stack *>   bsscraparray.inl:23
namespace f4m_1401b0080 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401b0080 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1401b0080* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1401b0080* Cls1401b0080::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1401b0080

// @f4 0x1401b00a0
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401b00b0 {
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
}   // namespace f4m_1401b00b0

// @f4 0x1401b00c0
// BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>::BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1401b00d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401b00d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1401b00d0* BSTArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls1401b00d0* Cls1401b00d0::BSTArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1401b00d0

// @f4 0x1401b00f0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1401b0100 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1401b0100

// @f4 0x1401b0140
// BSTEventSource<BGSInventoryListEvent::Event>::BSTEventSource<BGSInventoryListEvent::Event>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1401b0150 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1401b0150
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401b0340
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401b0350 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSInventoryListEvent_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1401b0350

// @f4 0x1401b0380
// BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>::~BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401b0390 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1401b0390

// @f4 0x1401b03b0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::~BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401b03c0 {
extern void BGSInventoryItem_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_3(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BGSInventoryItem_dtor(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1401b03c0

// @f4 0x1401b0450
// BSTEventSource<BGSInventoryListEvent::Event>::~BSTEventSource<BGSInventoryListEvent::Event>
namespace f4m_1401b0460 {
struct BGSInventoryListEvent_EventSink;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BGSInventoryListEvent_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSInventoryListEvent::Event>
struct BGSInventoryListEvent_EventSource {
    BSSpinLock lock;
    BGSInventoryListEvent_EventSinkPtrArray sinks;
    BGSInventoryListEvent_EventSinkPtrArray pendingRegisters;
    BGSInventoryListEvent_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSInventoryListEvent_EventSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1401b0460

// @f4 0x1401b05b0
// BGSInventoryItem::`scalar deleting destructor'
namespace f4m_1401b05c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSInventoryItem_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSInventoryItem_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSInventoryItem_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401b05c0

// @f4 0x1401b0610
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401b0620 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_4(BSTEventSinkBGSInventoryListEvent_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSInventoryListEvent_EventPtrArray::BSTArray_Add_4(BSTEventSinkBGSInventoryListEvent_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSInventoryListEvent_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(data)[index]) BSTEventSinkBGSInventoryListEvent_Event*(item);
    }
    return index;
}
}   // namespace f4m_1401b0620

// @f4 0x1401b0670
// BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1401b0680 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_5(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1401b0680

// @f4 0x1401b06d0
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401b06e0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1401b06e0

// @f4 0x1401b0710
// BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401b0720 {
struct BGSInventoryItem_Stack;  // BGSInventoryItem::Stack
class ScrapHeap;

// BSTArray<BGSInventoryItem::Stack*, BSScrapArrayAllocator>
struct BGSInventoryItem_StackPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSInventoryItem_StackPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSInventoryItem_Stack*));
}
}   // namespace f4m_1401b0720

// @f4 0x1401b0790
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401b07a0 {
struct BGSInventoryItem;  // BGSInventoryItem

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>
struct BGSInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSInventoryItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSInventoryItem) */);
}
}   // namespace f4m_1401b07a0

// @f4 0x1401b07d0
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401b07e0 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSInventoryListEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401b07e0

// @f4 0x1401b0800
// BSTArray<BGSInventoryItem::Stack *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401b0810 {
struct ScrapBuffer14035 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

extern void BSScrapArrayAllocator_Deallocate(ScrapBuffer14035* buffer);

// src: reasoned name (empties the buffer, optionally releasing its storage)
void BSTArray_Clear(ScrapBuffer14035* buffer, bool release)
{
    if (buffer->data) {
        if (release)
            BSScrapArrayAllocator_Deallocate(buffer);
        buffer->size = 0;
    }
}
}   // namespace f4m_1401b0810

// @f4 0x1401b0830
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401b0840 {
extern "C" void BGSInventoryItem_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BGSInventoryItem_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1401b0840

// @f4 0x1401b0970
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401b0980 {
void BGSInventoryItem_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BGSInventoryItem_dtor(entry);
        ++entry;
    }
}
}   // namespace f4m_1401b0980

// @f4 0x1401b0b40
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401b0b50 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSInventoryListEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSInventoryListEvent_Event*));
}
}   // namespace f4m_1401b0b50

// @f4 0x1401b0b70
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1401b0b80 {
struct BGSInventoryItem;  // BGSInventoryItem

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>
struct BGSInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSInventoryItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSInventoryItem) */);
}
}   // namespace f4m_1401b0b80

// @f4 0x1401b0ba0
// BSTEventSource<BGSInventoryListEvent::Event>::Notify   bstevent.h:207
namespace f4m_1401b0bb0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401b0bb0Functor {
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
        Unknown1401b0bb0Functor functor;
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

class UnknownEvent1401b0bb0;
class Unknown1401b0bb0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1401b0bb0 {
public:
    virtual ~UnknownSink1401b0bb0();
    virtual int ProcessEvent(const UnknownEvent1401b0bb0* event, Unknown1401b0bb0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1401b0bb0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1401b0bb0*> sinks;
    BSTArray<UnknownSink1401b0bb0*> pendingRegisters;
    BSTArray<UnknownSink1401b0bb0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent1401b0bb0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1401b0bb0::BSTEventSource_Notify(const UnknownEvent1401b0bb0* event)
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
}   // namespace f4m_1401b0bb0

// @f4 0x1401b0f80
// BGSInventoryList::InventoryWeightFunctor::QWeight   bgsinventorylist.h:79
namespace f4m_1401b0f90 {
// Returns the float stored at offset 0x08 of the object.
float BGSInventoryList_InventoryWeightFunctor_QWeight(float* self)
{
    return self[2];
}
}   // namespace f4m_1401b0f90

// @f4 0x1401b0f90
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1401b0fa0 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBGSInventoryListEvent_EventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBGSInventoryListEvent_Event*));
    size -= count;
}
}   // namespace f4m_1401b0fa0

// @f4 0x1401b0ff0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1401b1000 {
// Elements of this array are 16 bytes and are destroyed through an out-of-line helper.
struct Item {
    void* key;
    void* value;
};

extern void BGSInventoryItem_dtor(void* item);

// A growable array: the heap block first, then the element count.
class ItemArray {
public:
    BSTArrayHeapAllocator allocator;  // data at +0x00, capacity at +0x08
    BSTArrayBase base;                // size at +0x10
};

// Removes count elements starting at index: destroys them, slides the rest of
// the block into place and shrinks the array.
void BSTArray_RemoveFast_2(ItemArray* self, uint32_t index, uint32_t count) {
    uint32_t tail = self->base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    Item* item = static_cast<Item*>(self->allocator.data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        BGSInventoryItem_dtor(item);
        ++item;
    }
    self->base.MoveItems(self->allocator.data, index, self->base.size - moveCount, moveCount, sizeof(Item));
    self->base.size -= count;
}
}   // namespace f4m_1401b1000

// @f4 0x1401b11f0
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_1401b1200 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401b1200 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_1401b1200* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401b1200

// @f4 0x1401b1210
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_1401b1220 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401b1220 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_2(Owner_1401b1220* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401b1220

// @f4 0x1401b1230
// BSTArray<BSTEventSink<BGSInventoryListEvent::Event> *,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1401b1240 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1401b1240

// @f4 0x1401b1260
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1401b1270 {
uint64_t BSTArray_end_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) << 4) + value2);
    return arg2;
}
}   // namespace f4m_1401b1270
