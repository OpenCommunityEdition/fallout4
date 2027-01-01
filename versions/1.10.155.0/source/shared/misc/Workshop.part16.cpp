#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x140234020
// BSTArray<TESObjectREFR *,BSScrapArrayAllocator>::BSTArray<TESObjectREFR *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140234030 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140234030 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140234030* BSTArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls140234030* Cls140234030::BSTArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140234030

// @f4 0x140234050
// BSTArray<Workshop::WorkshopMenuNode *,BSTArrayHeapAllocator>::BSTArray<Workshop::WorkshopMenuNode *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140234060 {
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
}   // namespace f4m_140234060

// @f4 0x140234070
// BSTArray<bhkNPCollisionObject *,BSTArrayHeapAllocator>::BSTArray<bhkNPCollisionObject *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140234080 {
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
}   // namespace f4m_140234080

// @f4 0x140234090
// BSTArray<hknpShape *,BSTArrayHeapAllocator>::BSTArray<hknpShape *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402340a0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402340a0

// @f4 0x1402340b0
// BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402340c0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402340c0

// @f4 0x1402340d0
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1402340e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402340e0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402340e0* BSTArray_ctor_6();
};

extern void BSTArrayBase_ctor(void*);

Cls1402340e0* Cls1402340e0::BSTArray_ctor_6()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402340e0

// @f4 0x140234100
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140234110 {
struct ArrayEntry
{
    void* key;
    void* value;
};

class BSTArrayHeapAllocator
{
public:
    ArrayEntry* storage;
    uint32_t capacity;
};

struct BSTArrayCount
{
    uint32_t count;
};

template <class Allocator>
struct BSTArrayAllocatorFunctor
{
    virtual bool Reserve(uint32_t count, uint32_t elementSize);
    Allocator* allocator;

    explicit BSTArrayAllocatorFunctor(Allocator* heap) : allocator(heap) {}
};

struct EntryArray : BSTArrayHeapAllocator
{
    BSTArrayCount count;
    EntryArray* BSTArray_ctor_7(uint32_t capacity);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayCount* count);
bool BSTArrayBase_InitialReserve(BSTArrayCount* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);

EntryArray* EntryArray::BSTArray_ctor_7(uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(this);
    BSTArrayBase_InitialReserve(&count, &reserve, capacity, sizeof(ArrayEntry));
    return this;
}
}   // namespace f4m_140234110

// @f4 0x140234160
// BSTArray<BSTTuple<TESForm *,unsigned int>,BSScrapArrayAllocator>::BSTArray<BSTTuple<TESForm *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140234170 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_8(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_140234170
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402341d0
// BSTArray<PowerUtils::GridConnection,BSScrapArrayAllocator>::BSTArray<PowerUtils::GridConnection,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1402341e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402341e0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402341e0* BSTArray_ctor_9();
};

extern void BSTArrayBase_ctor(void*);

Cls1402341e0* Cls1402341e0::BSTArray_ctor_9()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402341e0

// @f4 0x140234200
// BSTArray<PowerUtils::GridSaveLoadData,BSTArrayHeapAllocator>::BSTArray<PowerUtils::GridSaveLoadData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140234210 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140234210

// @f4 0x140234220
// BSTArray<Workshop::MovingStackedItem,BSTArrayHeapAllocator>::BSTArray<Workshop::MovingStackedItem,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140234230 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_11(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140234230

// @f4 0x140234240
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSScrapArrayAllocator>::BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140234250 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140234250 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140234250* BSTArray_ctor_12();
};

extern void BSTArrayBase_ctor(void*);

Cls140234250* Cls140234250::BSTArray_ctor_12()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140234250

// @f4 0x140234270
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >,BSScrapArrayAllocator>::BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObje   bstarray.inl:43
namespace f4m_140234280 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140234280 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140234280* BSTArray_ctor_13();
};

extern void BSTArrayBase_ctor(void*);

Cls140234280* Cls140234280::BSTArray_ctor_13()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140234280

// @f4 0x1402342a0
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeap   bstarray.inl:43
namespace f4m_1402342b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_14(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402342b0

// @f4 0x140234670
// BSTBTree<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectAren   bstbtree.h:1214
namespace f4m_140234680 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140234680

// @f4 0x1402346c0
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,B   bstbtree.h:227
namespace f4m_1402346d0 {
struct ArenaAllocator
{
    void* arena;
};

struct TableStorage
{
    uint64_t allocationWord00;
    uint64_t allocationWord08;
    uint64_t allocationWord10;
    uint64_t allocationWord18;
    uint64_t allocationWord20;
    uint64_t allocationWord28;
    void* firstEntry;
    uint64_t storageWord38;
    uint64_t storageWord40;
    uint64_t storageWord48;
    uint64_t storageWord50;
    uint64_t storageWord58;
    uint64_t storageWord60;
    uint32_t entryCount;
};

struct ArenaTable
{
    ArenaAllocator allocator;
    uint32_t entryCount;
    uint32_t bucketShift;
    TableStorage* storage;
    void* lastEntry;
};

ArenaAllocator* BSTObjectArenaScrapAllocBase_ctor(ArenaAllocator* allocator);
TableStorage* BSTObjectArenaScrapAlloc_Allocate(ArenaAllocator* allocator, uint32_t size);

ArenaTable* BSTBTreePolicy_ctor(ArenaTable* table)
{
    BSTObjectArenaScrapAllocBase_ctor(&table->allocator);
    table->bucketShift = 6;
    table->entryCount = 0;
    table->storage = 0;
    table->lastEntry = 0;
    TableStorage* storage = BSTObjectArenaScrapAlloc_Allocate(&table->allocator, 128);
    storage->entryCount = 0;
    storage->firstEntry = 0;
    table->storage = storage;
    return table;
}
}   // namespace f4m_1402346d0

// @f4 0x1402347a0
// BSTEventSource<Workshop::BuildableAreaEvent>::BSTEventSource<Workshop::BuildableAreaEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1402347b0 {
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
}   // namespace f4m_1402347b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234810
// BSTEventSource<Workshop::ItemDestroyedEvent>::BSTEventSource<Workshop::ItemDestroyedEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234820 {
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
EventSourceState* BSTEventSource_ctor_2(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234820
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234880
// BSTEventSource<Workshop::ItemGrabbedEvent>::BSTEventSource<Workshop::ItemGrabbedEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234890 {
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
EventSourceState* BSTEventSource_ctor_3(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234890
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1402348f0
// BSTEventSource<Workshop::ItemMovedEvent>::BSTEventSource<Workshop::ItemMovedEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234900 {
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
EventSourceState* BSTEventSource_ctor_4(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234900
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234960
// BSTEventSource<Workshop::ItemPlacedEvent>::BSTEventSource<Workshop::ItemPlacedEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234970 {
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
EventSourceState* BSTEventSource_ctor_5(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234970
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1402349d0
// BSTEventSource<Workshop::ItemRepairedEvent>::BSTEventSource<Workshop::ItemRepairedEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1402349e0 {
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
EventSourceState* BSTEventSource_ctor_6(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1402349e0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234a40
// BSTEventSource<Workshop::ItemScrappedEvent>::BSTEventSource<Workshop::ItemScrappedEvent>   bstevent.h:126
namespace f4m_140234a50 {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140234a50 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140234a50() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140234a50 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140234a50() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource_140234a50 {
    EventLock_140234a50 lock;
    SinkArray_140234a50 sinks;
    SinkArray_140234a50 addBuffer;
    SinkArray_140234a50 removeBuffer;
    bool notifying;

    BSTEventSource_140234a50();
};

BSTEventSource_140234a50::BSTEventSource_140234a50() {
    notifying = false;
}
}   // namespace f4m_140234a50

// @f4 0x140234ab0
// BSTEventSource<PickRefUpdateEvent>::BSTEventSource<PickRefUpdateEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234ac0 {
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
EventSourceState* BSTEventSource_ctor_7(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234ac0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234b20
// BSTEventSource<Workshop::PlacementStatusEvent>::BSTEventSource<Workshop::PlacementStatusEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234b30 {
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
EventSourceState* BSTEventSource_ctor_8(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234b30
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234b90
// BSTEventSource<Workshop::PowerOffEvent>::BSTEventSource<Workshop::PowerOffEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234ba0 {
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
EventSourceState* BSTEventSource_ctor_9(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234ba0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234c00
// BSTEventSource<Workshop::PowerOnEvent>::BSTEventSource<Workshop::PowerOnEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234c10 {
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
EventSourceState* BSTEventSource_ctor_10(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234c10
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234c70
// BSTEventSource<Workshop::WorkshopModeEvent>::BSTEventSource<Workshop::WorkshopModeEvent>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234c80 {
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
EventSourceState* BSTEventSource_ctor_11(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234c80
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234d40
// BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *,TESObjectREFR *,BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<B   bsthashmap.h:153
namespace f4m_140234d50 {
struct PooledBlock {
    char pad00[0x30];
    PooledBlock* next; // 30
    char pad38[0x30];
    uint32_t used;     // 68
};

struct PooledBlockAllocator {
    char pad00[8];
    uint32_t blockCount;   // 08
    uint32_t growShift;    // 0c
    PooledBlock* current;  // 10
    PooledBlock* freeList; // 18
};

void BSTObjectArenaScrapAllocBase_ctor(PooledBlockAllocator* allocator);
PooledBlock* BSTObjectArenaScrapAlloc_Allocate(PooledBlockAllocator* allocator, uint32_t size);

// src: reasoned name (sets up the allocator and its first empty block)
PooledBlockAllocator* InitPooledBlockAllocator(PooledBlockAllocator* allocator)
{
    BSTObjectArenaScrapAllocBase_ctor(allocator);
    allocator->growShift = 6;
    allocator->blockCount = 0;
    allocator->current = 0;
    allocator->freeList = 0;
    PooledBlock* block = BSTObjectArenaScrapAlloc_Allocate(allocator, 0x80);
    block->used = 0;
    block->next = 0;
    allocator->current = block;
    return allocator;
}
}   // namespace f4m_140234d50

// @f4 0x140234db0
// BSTObjectArena<TESObjectREFR *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<TESObjectREFR *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140234dc0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140234dc0

// @f4 0x140234df0
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140234e00 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140234e00

// @f4 0x140234e30
// BSTObjectArena<PowerUtils::GridSaveLoadData,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<PowerUtils::GridSaveLoadData,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140234e40 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_3(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140234e40

// @f4 0x140234e70
// BSTObjectArena<hknpBodyId,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<hknpBodyId,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140234e80 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_4(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140234e80
