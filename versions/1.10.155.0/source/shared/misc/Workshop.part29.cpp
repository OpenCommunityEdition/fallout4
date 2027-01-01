#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>

// @f4 0x14022a010
// Workshop::QSource<Workshop::ItemMovedEvent>   workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a020 {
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

extern EventSourceState DAT_1458e0c20;
extern uint32_t DAT_1458e0c78;
extern void QSource_2_destroy_eventSource();
extern int atexit_f(void (*cleanup)());

EventSourceState* Workshop_QSource()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0c78 & initialized) == 0) {
        DAT_1458e0c78 |= initialized;
        DAT_1458e0c20.Initialize();
        atexit_f(&QSource_2_destroy_eventSource);
    }
    return &DAT_1458e0c20;
}
}   // namespace f4m_14022a020
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a0b0
// Workshop::QSource<Workshop::ItemPlacedEvent>   workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a0c0 {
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

extern EventSourceState DAT_1458e0e80;
extern uint32_t DAT_1458e0ed8;
extern void QSource_2_destroy_eventSource_2();
extern int atexit_f(void (*cleanup)());

EventSourceState* Workshop_QSource_2()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0ed8 & initialized) == 0) {
        DAT_1458e0ed8 |= initialized;
        DAT_1458e0e80.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_2);
    }
    return &DAT_1458e0e80;
}
}   // namespace f4m_14022a0c0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a150
// Workshop::QSource<Workshop::ItemRepairedEvent>   workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a160 {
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

extern EventSourceState DAT_1458e0d40;
extern uint32_t DAT_1458e0d98;
extern void QSource_2_destroy_eventSource_3();
extern int atexit_f(void (*cleanup)());

EventSourceState* Workshop_QSource_3()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0d98 & initialized) == 0) {
        DAT_1458e0d98 |= initialized;
        DAT_1458e0d40.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_3);
    }
    return &DAT_1458e0d40;
}
}   // namespace f4m_14022a160
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a1f0
// Workshop::QSource<Workshop::ItemScrappedEvent>   workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a200 {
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

extern EventSourceState DAT_1458e0fd0;
extern uint32_t DAT_1458e1028;
extern void QSource_2_destroy_eventSource_4();
extern int atexit_f(void (*cleanup)());

EventSourceState* Workshop_QSource_4()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e1028 & initialized) == 0) {
        DAT_1458e1028 |= initialized;
        DAT_1458e0fd0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_4);
    }
    return &DAT_1458e0fd0;
}
}   // namespace f4m_14022a200
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a290
// Workshop::QSource<PickRefUpdateEvent>   workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a2a0 {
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

extern EventSourceState DAT_1458e0ce0;
extern uint32_t DAT_1458e0d38;
extern void QSource_2_destroy_eventSource_5();
extern int atexit_f(void (*cleanup)());

EventSourceState* Workshop_QSource_5()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0d38 & initialized) == 0) {
        DAT_1458e0d38 |= initialized;
        DAT_1458e0ce0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_5);
    }
    return &DAT_1458e0ce0;
}
}   // namespace f4m_14022a2a0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a330
// Workshop::QSource<Workshop::PlacementStatusEvent>   workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a340 {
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

extern EventSourceState DAT_1458e0f70;
extern uint32_t DAT_1458e0fc8;
extern void QSource_2_destroy_eventSource_6();
extern int atexit_f(void (*cleanup)());

EventSourceState* Workshop_QSource_6()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0fc8 & initialized) == 0) {
        DAT_1458e0fc8 |= initialized;
        DAT_1458e0f70.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_6);
    }
    return &DAT_1458e0f70;
}
}   // namespace f4m_14022a340
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a3d0
// Workshop::QSource<Workshop::PowerOffEvent>   workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a3e0 {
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

extern EventSourceState DAT_1458e0b50;
extern uint32_t DAT_1458e0ba8;
extern void QSource_2_destroy_eventSource_7();
extern int atexit_f(void (*cleanup)());

EventSourceState* Workshop_QSource_7()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0ba8 & initialized) == 0) {
        DAT_1458e0ba8 |= initialized;
        DAT_1458e0b50.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_7);
    }
    return &DAT_1458e0b50;
}
}   // namespace f4m_14022a3e0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a470
// Workshop::QSource<Workshop::PowerOnEvent>   workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a480 {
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

extern EventSourceState DAT_1458e0bb0;
extern uint32_t DAT_1458e0c08;
extern void QSource_2_destroy_eventSource_8();
extern int atexit_f(void (*cleanup)());

EventSourceState* Workshop_QSource_8()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0c08 & initialized) == 0) {
        DAT_1458e0c08 |= initialized;
        DAT_1458e0bb0.Initialize();
        atexit_f(&QSource_2_destroy_eventSource_8);
    }
    return &DAT_1458e0bb0;
}
}   // namespace f4m_14022a480
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a510
// Workshop::QSource<Workshop::WorkshopModeEvent>   workshop.cpp:4544
namespace f4m_14022a520 {
struct EventArrayStorage;

struct DispatchLock
{
    union
    {
        uint32_t owner;
        volatile uint64_t state;
    };
};

extern DispatchLock DAT_1458e0e20;
extern uint32_t DAT_1458e0e24;
extern EventArrayStorage DAT_1458e0e28;
extern uint32_t DAT_1458e0e38;
extern EventArrayStorage DAT_1458e0e40;
extern uint32_t DAT_1458e0e50;
extern EventArrayStorage DAT_1458e0e58;
extern uint32_t DAT_1458e0e68;
extern bool DAT_1458e0e70;
extern uint32_t DAT_1458e0e78;

void BSTArrayHeapAllocator_ctor(EventArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);
void QSource_2_destroy_eventSource_9();
int atexit_f(void (*cleanup)());

DispatchLock* Workshop_QSource_9()
{
    if (!(DAT_1458e0e78 & 1))
    {
        DAT_1458e0e78 |= 1;
        DAT_1458e0e20.owner = 0;
        DAT_1458e0e24 = 0;
        (void)DAT_1458e0e20.state;
        BSTArrayHeapAllocator_ctor(&DAT_1458e0e28);
        BSTArrayBase_ctor(&DAT_1458e0e38);
        BSTArrayHeapAllocator_ctor(&DAT_1458e0e40);
        BSTArrayBase_ctor(&DAT_1458e0e50);
        BSTArrayHeapAllocator_ctor(&DAT_1458e0e58);
        BSTArrayBase_ctor(&DAT_1458e0e68);
        void (*cleanup)() = QSource_2_destroy_eventSource_9;
        DAT_1458e0e70 = false;
        atexit_f(cleanup);
    }
    return &DAT_1458e0e20;
}
}   // namespace f4m_14022a520

// @f4 0x14022aad0
// BSTScatterTableKernel<BSTScatterTableTraits<PowerUtils::GridConnection,PowerUtils::GridConnection,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>,BSTScatterTableHeapA   bstscattertable.h:438
namespace f4m_14022aae0 {
struct KeyPair_14022aae0 { uint32_t a; uint32_t b; };

struct ScatterEntry_14022aae0 {
    KeyPair_14022aae0 key;
    ScatterEntry_14022aae0* next;
    ScatterEntry_14022aae0(const KeyPair_14022aae0& newKey, ScatterEntry_14022aae0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_14022aae0;
extern ScatterEntry_14022aae0* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_14022aae0* table, ScatterEntry_14022aae0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, KeyPair_14022aae0 key, uint32_t seed);

struct ScatterTable_14022aae0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14022aae0* sentinel;
    bool SetAt(ScatterEntry_14022aae0* entries, uint32_t hash, const KeyPair_14022aae0* key);
};

// src: PC_PDB_2019 0x14022aae0
bool ScatterTable_14022aae0::SetAt(ScatterEntry_14022aae0* entries, uint32_t hash, const KeyPair_14022aae0* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_14022aae0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14022aae0(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14022aae0* cur = entry;
            do {
                if (cur->key.a == key->a && cur->key.b == key->b) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14022aae0* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_14022aae0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14022aae0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14022aae0), entry, sizeof(ScatterEntry_14022aae0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14022aae0(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14022aae0

// @f4 0x14022ade0
// SortedInsert<Workshop::WorkshopMenuNode *,<lambda_2225447fb66634e855bb228ad83b0164>,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_14022adf0 {
template <class T, class Allocator> class BSTArray;
class SortedEntry;
typedef BSTArray<SortedEntry*, BSTArrayHeapAllocator> SortedEntries;

int FindFirstGreaterEqualSorted(const SortedEntries& entries, SortedEntry* const& entry,
                  void* context, bool& found);
void BSTArray_Insert(SortedEntries& entries, uint32_t index, SortedEntry* const& entry);

// src: binary search followed by insertion of a pointer at the returned index.
int InsertSortedEntry(SortedEntries& entries, SortedEntry* const& entry, void* context)
{
    bool found;
    int index = FindFirstGreaterEqualSorted(entries, entry, context, found);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_14022adf0

// @f4 0x14022ae30
// PowerUtils::PowerGrid::TraverseConnections<<lambda_7cd6534068cb569a8c11961e3af7498c> >   workshop.cpp:3096
namespace f4m_14022ae40 {
struct Registry;
struct VisitContext;

struct RegistryEntry
{
    void* dispatch;
    void* owner;
    uint32_t flags;
    uint32_t id;
};

struct ObjectHandle
{
    uint32_t value;
};

struct ScratchArrayBase
{
    void* heap;
    ObjectHandle* entries;
    uint32_t size;
};

struct ScratchArray : ScratchArrayBase
{
    uint32_t insertionState;
};

struct ScratchAllocator
{
    const void* dispatch;
    ScratchArrayBase* array;
};

extern const void* DAT_142c49db8[];
void BSTArrayBase_ctor(uint32_t* state);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* state, ScratchAllocator* allocator, uint32_t size, uint32_t elementSize);
void BSTArrayBase_dtor(uint32_t* state);
void BSScrapArrayAllocator_Deallocate(ScratchArrayBase* array);
bool PowerUtils_PowerGrid_ContainsNode(Registry* registry, RegistryEntry* entry);
void PowerUtils_PowerGrid_TraverseConnectionsRecursive(Registry* registry, uint32_t id, const ObjectHandle& handle, ScratchArray* handles, VisitContext* context);

bool PowerUtils_PowerGrid_TraverseConnections(Registry* registry, RegistryEntry* entry, const ObjectHandle& handle, VisitContext* context)
{
    if (PowerUtils_PowerGrid_ContainsNode(registry, entry))
    {
        ScratchArray handles;
        handles.heap = 0;
        handles.entries = 0;
        handles.size = 0;
        BSTArrayBase_ctor(&handles.insertionState);
        if (handle.value)
        {
            ScratchAllocator allocator = { DAT_142c49db8, &handles };
            uint32_t index = BSTArrayBase_AddUninitialized(&handles.insertionState, &allocator, handles.size, sizeof(ObjectHandle));
            if (index != UINT32_MAX)
            {
                ObjectHandle* destination = handles.entries + index;
                if (destination)
                    *destination = handle;
            }
        }
        PowerUtils_PowerGrid_TraverseConnectionsRecursive(registry, entry->id, handle, &handles, context);
        if (handles.entries)
        {
            BSScrapArrayAllocator_Deallocate(&handles);
            handles.insertionState = 0;
        }
        BSTArrayBase_dtor(&handles.insertionState);
        return true;
    }
    return false;
}
}   // namespace f4m_14022ae40
