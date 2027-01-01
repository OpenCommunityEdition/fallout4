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

// @f4 0x14022a5b0
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::RemoveEntry<BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR   bstbtree.h:666
namespace f4m_14022a5c0 {
struct Node {
    uint8_t pad0[0x30];
    Node* next;
    uint8_t pad38[0x30];
    int state;
};

struct Pool {
    uint8_t pad0[0x8];
    int count;
    uint8_t padc[0xc];
    Node* freeList;
};

bool BSTBTreePolicy_RemoveEntry(Pool* self, Node* node, int* out, void* a, void* b);

bool BSTBTreePolicy_RemoveEntry_2(Pool* self, Node** pp, void* a, void* b)
{
    Node* n = *pp;
    int removed = 0;
    bool r = BSTBTreePolicy_RemoveEntry(self, n, &removed, a, b);
    if (removed != 0) {
        if (n->state == 0) {
            Node* nx = n->next;
            if (nx) {
                *pp = nx;
                Node* head = self->freeList;
                n->next = head;
                (&n->state)[0] = 0;
                self->freeList = n;
            }
        }
    }
    self->count -= r;
    return r;
}
}   // namespace f4m_14022a5c0

// @f4 0x14022a630
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::RemoveEntry<BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR   bstbtree.h:695
namespace f4m_14022a640 {
class ScrapHeap;
class TESObjectREFR;

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Elem;
    };
};

struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
};

template <class Key, class Value, class EntryType, class Allocator, unsigned int SIZE, unsigned int FLAGS>
class BSTBTreePolicy : public Allocator
{
public:
    struct NoOpFunctor
    {
    };

    struct Node
    {
        EntryType Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

private:
    static void ShiftLeft(Node* apNode, unsigned int auiStart, unsigned int auiEnd);
    void HandleUnderflow(Node* apNode, Node* apChild, unsigned int& aruiHeightModified, unsigned int auiIndex);
    void RemoveEntryFromNonLeaf(Node* apNode, Node* apChild, unsigned int& aruiHeightModified, unsigned int auiIndex);
    template <class Functor>
    bool RemoveEntry(Node* apNode, unsigned int& aruiHeightModified, const Key& arKey, Functor& arFunctor);
};

// src: PC_PDB_2019 0x14022a640
template <class Key, class Value, class EntryType, class Allocator, unsigned int SIZE, unsigned int FLAGS>
template <class Functor>
bool BSTBTreePolicy<Key, Value, EntryType, Allocator, SIZE, FLAGS>::RemoveEntry(Node* apNode, unsigned int& aruiHeightModified, const Key& arKey, Functor& arFunctor)
{
    bool bRemoved = false;
    unsigned int uiLow = 0;
    unsigned int uiUsed = apNode->uiUsedEntries;
    unsigned int uiHigh = uiUsed;
    while (uiLow < uiHigh)
    {
        unsigned int uiMid = (uiLow + uiHigh) >> 1;
        if (arKey <= apNode->Entries[uiMid].Elem)
            uiHigh = uiMid;
        else
            uiLow = uiMid + 1;
    }
    Node* pChild = apNode->pNodes[uiHigh];
    if (uiHigh < uiUsed && apNode->Entries[uiHigh].Elem == arKey)
    {
        if (pChild == NULL)
        {
            --uiUsed;
            ShiftLeft(apNode, uiHigh, uiUsed);
            apNode->uiUsedEntries = uiUsed;
            aruiHeightModified = uiUsed < 3;
        }
        else
        {
            RemoveEntryFromNonLeaf(apNode, pChild, aruiHeightModified, uiHigh);
            if (aruiHeightModified)
                HandleUnderflow(apNode, pChild, aruiHeightModified, uiHigh);
        }
        bRemoved = true;
    }
    else if (pChild)
    {
        bRemoved = RemoveEntry(pChild, aruiHeightModified, arKey, arFunctor);
        if (aruiHeightModified)
            HandleUnderflow(apNode, pChild, aruiHeightModified, uiHigh);
    }
    return bRemoved;
}

typedef BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> ReferenceTreePolicy;
template bool ReferenceTreePolicy::RemoveEntry<ReferenceTreePolicy::NoOpFunctor>(Node*, unsigned int&, TESObjectREFR* const&, NoOpFunctor&);
}   // namespace f4m_14022a640

// @f4 0x14022a770
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::Search<BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectAre   bstbtree.h:966
namespace f4m_14022a780 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// A node of a B-tree keyed by unsigned 32-bit hashes.
struct BTreeNode
{
    uint32_t keys[8];        // 0x00
    BTreeNode* children[9];  // 0x20
    uint32_t count;          // 0x68

    bool BSTBTreePolicy_Search(const uint32_t* key);
};

// Looks a key up in a B-tree, descending through the child at the lower bound.
bool BTreeNode::BSTBTreePolicy_Search(const uint32_t* key)
{
    BTreeNode* node = this;
    do
    {
        uint32_t count = node->count;
        uint32_t low = 0;
        uint32_t index = node->count;
        if (count != 0)
        {
            uint32_t target = *key;
            while (low < index)
            {
                uint32_t mid = (low + index) / 2;
                if (target <= node->keys[mid])
                    index = mid;
                else
                    low = mid + 1;
            }
            if (index < count && node->keys[index] == target)
                return true;
        }
        node = node->children[index];
    } while (node);
    return false;
}
}   // namespace f4m_14022a780

// @f4 0x14022a7f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:438
namespace f4m_14022a800 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14022a800

// @f4 0x14022a960
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPo   bstscattertable.h:438
namespace f4m_14022a970 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14022a970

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

// @f4 0x14022ac10
// BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<unsigned int,unsigned int,BSTScrapSet<unsigned int>::Entry,BSTObject   bstbtree.h:251
namespace f4m_14022ac20 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_14022ac20

// @f4 0x14022ac30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:1058
namespace f4m_14022ac40 {
struct FormMapEntry
{
    uint32_t formId;
    void* value;
    FormMapEntry* next;
};

struct FormMap
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    FormMapEntry* chainEnd;
    void* allocator;
    FormMapEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t formId, uint32_t seed);
void BSTScatterTableBase_Rehash(FormMap* map);
bool BSTScatterTableKernel_SetAt(FormMap* map, FormMapEntry* entries, uint32_t hash,
                  const uint32_t* formId, void* const* value, void* insertionContext);

void BSTScatterTableBase_SetAtImpl(FormMap* map, const uint32_t* formId, void* const* value,
                   void* insertionContext)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, *formId, 0);
    const uint32_t hash = computedHash;

    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, formId, value, insertionContext))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14022ac40

// @f4 0x14022acc0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,BSTArray<BSTTuple3<TESObjectREFR *,float,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPoli   bstscattertable.h:1058
namespace f4m_14022acd0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_14022acd0

// @f4 0x14022ad50
// BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection,PowerUtils::GridConnection,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>,BSTScatterTableHeapAll   bstscattertable.h:1058
namespace f4m_14022ad60 {
struct HashEntry;
struct InsertPolicy;

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t* key, const InsertPolicy* policy, bool* inserted);
void BSTScatterTableBase_Rehash_3(HashTable* table);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashTable* table, const uint64_t* key,
                   const InsertPolicy* policy, bool* inserted)
{
    const uint32_t hash = HashKey(*key);

    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, hash, key, policy, inserted))
    {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_14022ad60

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
