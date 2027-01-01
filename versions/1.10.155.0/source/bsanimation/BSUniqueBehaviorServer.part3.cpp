#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <cstdint>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <Windows.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141717810
// UniqueBehaviorServer::InitSDM   bsuniquebehaviorserver.cpp:159
namespace f4m_141717820 {
// The engine's thread-local guard word used during initialisation.
extern "C" __declspec(thread) uint32_t etMemContextS;

// Runs the guarded initialisation step.  src: reasoned name
extern "C" void BSTSingletonSDMBase_InitSDM();

// Builds the shared object.  src: reasoned name
extern "C" void* CleanupQueue_ctor(void* descriptor);

// The lazily created shared object.
// src: shared symbol map
extern "C" void* DAT_145b05780;

// The descriptor handed to the builder.
// src: shared symbol map
extern "C" char DAT_145b05800[];

// Creates the shared object once, under the thread-local guard.
// src: reasoned name
void SharedObject_EnsureCreated()
{
    struct TlsState { uint32_t saved; };
    TlsState state;
    state.saved = etMemContextS;
    etMemContextS = 0x73;

    BSTSingletonSDMBase_InitSDM();

    if (DAT_145b05780 == NULL)
        DAT_145b05780 = CleanupQueue_ctor(DAT_145b05800);

    etMemContextS = state.saved;
}
}   // namespace f4m_141717820

// @f4 0x141717920
// UniqueBehaviorServer::GetUniqueBehaviors   bsuniquebehaviorserver.cpp:174
namespace f4m_141717930 {
// Hands the argument to the manager in DAT_145b05778 (UniqueBehaviorServerHelper_GetUniqueBehaviors), when it exists, inside the thread's memory
// context 0x73, restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope141717930
{
    MemoryContextScope141717930(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope141717930() { etMemContextS = saved; }

    uint32_t saved;
};

struct Manager141717930;
extern Manager141717930* DAT_145b05778;
void UniqueBehaviorServerHelper_GetUniqueBehaviors(Manager141717930* manager, void* argument) throw();

void Submit141717930(void* argument)
{
    MemoryContextScope141717930 scope(0x73);
    if (DAT_145b05778)
        UniqueBehaviorServerHelper_GetUniqueBehaviors(DAT_145b05778, argument);
}
}   // namespace f4m_141717930

// @f4 0x141717980
// UniqueBehaviorServer::ReturnBehaviors   bsuniquebehaviorserver.cpp:182
namespace f4m_141717990 {
// Hands the argument to the manager in DAT_145b05778 (UniqueBehaviorServerHelper_ReturnBehaviors), when it exists, inside the thread's memory
// context 0x73, restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope141717990
{
    MemoryContextScope141717990(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope141717990() { etMemContextS = saved; }

    uint32_t saved;
};

struct Manager141717990;
extern Manager141717990* DAT_145b05778;
void UniqueBehaviorServerHelper_ReturnBehaviors(Manager141717990* manager, void* argument) throw();

void Submit141717990(void* argument)
{
    MemoryContextScope141717990 scope(0x73);
    if (DAT_145b05778)
        UniqueBehaviorServerHelper_ReturnBehaviors(DAT_145b05778, argument);
}
}   // namespace f4m_141717990

// @f4 0x1417179f0
// <lambda_e8565f38a13837ed9dd4a2fac058720c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141717a00 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e8565f38_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141717a00

// @f4 0x141717a80
// <lambda_8a84776071d2f1c3b28786a64faadd3c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141717a90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141717a90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141717a90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141717a90* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141717a90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_8a847760_op_call(void* context, Entry141717a90** item)
{
    EntryManager141717a90* manager = DAT_1438ccfd0;
    Entry141717a90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141717a90

// @f4 0x141717ad0
// <lambda_8a84776071d2f1c3b28786a64faadd3c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141717ae0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8a847760(ManagedObject* const& object)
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
}   // namespace f4m_141717ae0

// @f4 0x141717b30
// BSScrapArray<LoadedBehavior>::BSScrapArray<LoadedBehavior><LoadedBehavior,BSTSmallArrayHeapAllocator<8> >   bsscraparray.inl:84
namespace f4m_141717b40 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141717b40

// @f4 0x141717b50
// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::BSTArray<LoadedBehavior,BSScrapArrayAllocator><LoadedBehavior,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:121
namespace f4m_141717b60 {
class ScrapHeap; // src: PDB 1.10.155

// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    uint32_t uiAllocSize : 31;          // src: PDB 1.10.155
    uint32_t uiUsingInternalBuffer : 1; // src: PDB 1.10.155
    SmallArrayBuffer Buffer;
};

// BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>  // src: PDB 1.10.155
struct SmallLoadedBehaviorArray
{
    SmallArrayCore core; // 0x00
    BSTArrayBase base;   // 0x10
};

// LoadedBehavior  // src: PDB 1.10.155
struct LoadedBehavior
{
    void* spLoadedBehavior; // BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArray<LoadedBehavior, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapLoadedBehaviorArray
{
    BSScrapArrayAllocator allocator; // 0x00
    BSTArrayBase base;               // 0x18
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

extern "C" {
// BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c496c8[];
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, uint32_t auiReserveSize, uint32_t auiElemSize);
// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, uint32_t auiCapacity, uint32_t auiElemSize);
// LoadedBehavior::LoadedBehavior  // src: PDB 1.10.155
void LoadedBehavior_ctor(LoadedBehavior* apDest, const LoadedBehavior* apSource);
}

// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::BSTArray<...> copy constructor  // src: PDB 1.10.155
ScrapLoadedBehaviorArray* BSTArray_ctor(ScrapLoadedBehaviorArray* this_, const SmallLoadedBehaviorArray* aCopy)
{
    const LoadedBehavior* pEnd = nullptr;

    this_->allocator.pScrapHeap = nullptr;
    this_->allocator.pBuffer = nullptr;
    this_->allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&this_->base);

    uint32_t iSize = aCopy->base.size;

    ScrapAllocatorFunctor arFunctor;
    arFunctor.__vftable = DAT_142c49db8;
    arFunctor.pAllocator = &this_->allocator;
    BSTArrayBase_InitialReserve(&this_->base, &arFunctor, iSize, 8);

    uint32_t count = aCopy->base.size;
    const LoadedBehavior* p_Buffer;
    if (count == 0)
        p_Buffer = nullptr;
    else
        p_Buffer = aCopy->core.uiUsingInternalBuffer
            ? reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.internal)
            : reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.pExternal);

    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (count != 0)
    {
        const LoadedBehavior* pExternal;
        if (aCopy->core.uiUsingInternalBuffer)
            pExternal = reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.internal);
        else
            pExternal = reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.pExternal);
        pEnd = pExternal + count;
    }

    const void* baseVftable = DAT_142c496c8;
    for (; p_Buffer != pEnd; ++p_Buffer)
    {
        uint32_t uiAllocSize = this_->allocator.uiAllocSize;
        arFunctor.__vftable = DAT_142c49db8;
        arFunctor.pAllocator = &this_->allocator;
        uint32_t index = BSTArrayBase_AddUninitialized(&this_->base, &arFunctor, uiAllocSize, 8);
        arFunctor.__vftable = baseVftable;
        if (index != 0xFFFFFFFFu)
        {
            LoadedBehavior* dest = reinterpret_cast<LoadedBehavior*>(this_->allocator.pBuffer) + index;
            if (dest != nullptr)
                LoadedBehavior_ctor(dest, p_Buffer);
        }
    }
    return this_;
}
}   // namespace f4m_141717b60

// @f4 0x141717d50
// IDDQueueCollection::AddToQueue<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy   ideferreddeleter.h:479
namespace f4m_141717d60 {
class Object;
struct Arg2;

class Object
{

public:
	virtual unsigned char V0();
};

struct Member80_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x80];
	Member80_Arg2 k80;
};

extern __declspec(thread) unsigned int etMemContextS;
void QueueWithOverflow_Push(void*, unsigned __int64);
void CleanupQueue_CleanupNow(Arg2*, unsigned __int64);

void IDDQueueCollection_AddToQueue(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned char r0 = apThis->V0();
	if ((unsigned char)r0)
	{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x7a;
	QueueWithOverflow_Push(&apArg2->k80, auiArg1);
	etMemContextS = v0;
	return;
	}
	CleanupQueue_CleanupNow(apArg2, auiArg1);
}
}   // namespace f4m_141717d60

// @f4 0x141717e20
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:606
namespace f4m_141717e30 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_141717e30(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141717e30

// @f4 0x141717ef0
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTSca   bstscattertable.h:606
namespace f4m_141717f00 {
struct Bucket
{
    void* key;
    void* value;
    Bucket* next;
};

struct PointerTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Bucket* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt(Bucket* buckets, uint32_t hash, void* const& key);
};

bool PointerTable::BSTScatterTableKernel_ConditionalRemoveAt(Bucket* buckets, uint32_t hash, void* const& key)
{
    bool removed = false;
    if (buckets)
    {
        Bucket* current = buckets + (size_t(capacity - 1) & hash);
        if (current->next)
        {
            void* lookupKey = key;
            Bucket* previous = 0;
            do
            {
                if (current->key == lookupKey)
                {
                    Bucket* end = chainEnd;
                    Bucket* next = current->next;
                    removed = true;
                    if (next == end)
                    {
                        if (previous)
                            previous->next = end;
                        current->next = 0;
                    }
                    else
                    {
                        current->next = 0;
                        memcpy_s(current, sizeof(Bucket), next, sizeof(Bucket));
                        next->next = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    previous = current;
                    current = current->next;
                }
            } while (!removed && current != chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_141717f00

// @f4 0x141718490
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTSca   bstscattertable.h:438
namespace f4m_1417184a0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1417184a0

// @f4 0x141718690
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatt   bstscattertable.h:1058
namespace f4m_1417186a0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1417186a0

// @f4 0x141718a50
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoN   ideferreddeleter.h:513
namespace f4m_141718a60 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142dc2078;   // CleanupQueue vftable
extern void* DAT_145b05780;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor(ItemQueue_140d261c0* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145b05780 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142dc2078;
    queue.Init();
    if (DAT_145a73d10)
        IDDQueueCollection_RegisterQueue(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_141718a60

// @f4 0x141718b00
// BSTLocklessQueue::ObjMultiProdCons<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,64,0>::ObjMultiProdCons<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,64,0>
namespace f4m_141718b10 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141718b10

// @f4 0x141718b20
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,128,0>,BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,6   bstlocklessqueue.h:386
namespace f4m_141718b30 {
struct BehaviorGraphQueueItem {
    void* object;

    BehaviorGraphQueueItem() : object(0) {}
};

struct BehaviorGraphPointerQueue {
    BehaviorGraphQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    BehaviorGraphPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add(BehaviorGraphPointerQueue* queue, BehaviorGraphQueueItem* item);

// src: Reasoned from the BehaviorGraphQueuePolicy caller and the BSTLocklessQueue object layout.
struct BehaviorGraphObjectQueue {
    BehaviorGraphQueueItem data[64];
    BehaviorGraphPointerQueue queued;
    BehaviorGraphPointerQueue free;

    BehaviorGraphObjectQueue();
};

BehaviorGraphObjectQueue::BehaviorGraphObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add(&free, &data[i]);
}
}   // namespace f4m_141718b30

// @f4 0x141718d70
// QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,64>::QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,64>   ideferreddeleter.h:261
namespace f4m_141718d80 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor(void* self);

struct _141718d80_Base {
    _141718d80_Base() { BSTLocklessQueue_ObjQueueBase_ctor(this); }
    uint8_t pad[0xe00];
};

struct _141718d80_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _141718d80_Lock() : threadId(0), lockCount(0) {}
};

struct _141718d80_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _141718d80_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _141718d80_Cls : public _141718d80_Base {
public:
    // src: reasoned name
    _141718d80_Cls();
private:
    _141718d80_Lock lock_;
    _141718d80_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_141718d80_Cls::_141718d80_Cls() : _141718d80_Base(), lock_(), sub_() {}
}   // namespace f4m_141718d80

// @f4 0x141718e80
// BSScrapArray<LoadedBehavior>::~BSScrapArray<LoadedBehavior>
namespace f4m_141718e90 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_141718e90

// @f4 0x141719430
// QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,64>::~QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,64>
namespace f4m_141719440 {
// QueueWithOverflow_dtor: runs BSTObjectArena_dtor on its part at +0xE08, then BSTLocklessQueue_ObjQueueBase_dtor on itself.
// src: reasoned (name unknown)
struct Inner_141719440 {
    uint64_t unk00;  // 00

    void BSTObjectArena_dtor();
};

struct Object_141719440 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    Inner_141719440 part;  // E08

    void BSTLocklessQueue_ObjQueueBase_dtor();
    void QueueWithOverflow_dtor();
};

void Object_141719440::QueueWithOverflow_dtor()
{
    part.BSTObjectArena_dtor();
    BSTLocklessQueue_ObjQueueBase_dtor();
}
}   // namespace f4m_141719440

// @f4 0x141719460
// UniqueBehaviorServerHelper::~UniqueBehaviorServerHelper   bsuniquebehaviorserver.cpp:41
namespace f4m_141719470 {
struct Object;

struct Member18_Object
{
	char data[0x30];
};

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Member48_Object k48;
};

extern unsigned __int64 DAT_145b05778;
unsigned __int64 BSTScatterTableBase_dtor(void*);
unsigned __int64 BSTScatterTableBase_dtor_2(void*);

void UniqueBehaviorServerHelper_dtor(Object* apThis)
{
	unsigned __int64 r0 = BSTScatterTableBase_dtor(&apThis->k48);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSTScatterTableBase_dtor_2(&apThis->k18);
	unsigned __int64 v1 = r1;
	DAT_145b05778 = 0;
}
}   // namespace f4m_141719470

// @f4 0x141719660
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::`scalar deleting destructor'
namespace f4m_141719670 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CleanupQueue_dtor(apArg1, apArg2);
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
}   // namespace f4m_141719670

// @f4 0x1417196c0
// UniqueBehaviorServerHelper::`scalar deleting destructor'
namespace f4m_1417196d0 {
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void BSTScatterTableBase_dtor_2(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_145b05778;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* UniqueBehaviorServerHelper_scalar_deleting_destructor(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_dtor(p + 0x48);
    BSTScatterTableBase_dtor_2(p + 0x18);
    DAT_145b05778 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1417196d0

// @f4 0x141719820
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_141719830 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add(void* arg);
};

void QueueWithOverflow_Push(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x7a, restoring it afterwards.
void Owner::CleanupQueue_Add(void* arg)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x7a;
    QueueWithOverflow_Push(&member, arg);
    etMemContextS = saved;
}
}   // namespace f4m_141719830

// @f4 0x141719a90
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_141719aa0 {
// src: PC_PDB_2019 0x141719aa0

class hkbBehaviorGraph;

class BSTSmartPointerHavokRefCount {};

union RefCountWord {
    uint32_t value;
    struct Halves {
        uint16_t count;
        uint16_t lockFlag;
    } halves;
};

typedef volatile long InterlockedLong;

class hkbBehaviorGraphImpl {
public:
    void** vtable;
    RefCountWord refCount;
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* pPtr;

    void release()
    {
        hkbBehaviorGraphImpl* graph = reinterpret_cast<hkbBehaviorGraphImpl*>(pPtr);
        if (graph != 0 && graph->refCount.halves.lockFlag != 0) {
            uint32_t newCount = 0;
            for (;;) {
                const uint32_t oldCount = graph->refCount.value;
                newCount = (((oldCount - 1) ^ oldCount) & 0xffffu) ^ oldCount;
                if (_InterlockedCompareExchange(reinterpret_cast<InterlockedLong*>(&graph->refCount.value),
                                                static_cast<long>(newCount), static_cast<long>(oldCount))
                    == static_cast<long>(oldCount))
                    break;
            }
            if ((newCount & 0xffffu) == 0) {
                typedef void(__fastcall* DestroyFn)(hkbBehaviorGraphImpl*);
                hkbBehaviorGraphImpl* target = reinterpret_cast<hkbBehaviorGraphImpl*>(pPtr);
                (reinterpret_cast<DestroyFn>(target->vtable[3]))(target);
            }
        }
    }
};

template <class T, size_t N>
struct QueueWithOverflow {};

class CleanupQueue {
public:
    uint8_t padding[128];
    QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>, 64> ItemQueue;

    bool CleanNextItem();
};

bool QueueWithOverflow_Pop(void* queue, void* item);

// src: PC_PDB_2019 0x141719aa0
bool CleanupQueue_CleanNextItem(CleanupQueue* self)
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> topItem;
    topItem.pPtr = 0;
    const bool popped = QueueWithOverflow_Pop(&self->ItemQueue, &topItem);
    topItem.release();
    return popped;
}
}   // namespace f4m_141719aa0

// @f4 0x141719b20
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupNow   ideferreddeleter.h:553
namespace f4m_141719b30 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

class Shared_141719b30
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct ScopedMemoryContext_141719b30
{
    explicit ScopedMemoryContext_141719b30(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141719b30() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Owner_141719b30
{
    void CleanupQueue_CleanupNow(Shared_141719b30** handle);
};

void Owner_141719b30::CleanupQueue_CleanupNow(Shared_141719b30** handle)
{
    ScopedMemoryContext_141719b30 scope(0x7a);
    Shared_141719b30* p = *handle;
    if (p)
    {
        p->AddRef();
        p->Release();
    }
}
}   // namespace f4m_141719b30

// @f4 0x14171a030
// BSTSingletonSDMOpStaticBuffer<UniqueBehaviorServerHelper>::Destroy   bstsingleton.h:225
namespace f4m_14171a040 {
struct Object;

struct Member18_Object
{
	char data[0x30];
};

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Member48_Object k48;
};

extern unsigned __int64 DAT_145b05778;
unsigned __int64 BSTScatterTableBase_dtor(void*);
unsigned __int64 BSTScatterTableBase_dtor_2(void*);

void BSTSingletonSDMOpStaticBuffer_Destroy(Object* apThis)
{
	unsigned __int64 r0 = BSTScatterTableBase_dtor(&apThis->k48);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSTScatterTableBase_dtor_2(&apThis->k18);
	unsigned __int64 v1 = r1;
	DAT_145b05778 = 0;
}
}   // namespace f4m_14171a040

// @f4 0x14171a330
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_14171a340 {
// Returns the string "DeferredDeleter:hkbBehaviorGraph".  src: STRING "DeferredDeleter:hkbBehaviorGraph"
const char* GetDeferredDeleterHkbBehaviorGraphName()
{
    return "DeferredDeleter:hkbBehaviorGraph";
}
}   // namespace f4m_14171a340

// @f4 0x14171a930
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_14171a940 {
// CleanupQueue<BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems
// src: PDB 1.10.155
struct BehaviorGraphCleanupQueue {
    unsigned char ignored[0x680];
    unsigned int uiQueueStart;                // 0x680  src: PDB 1.10.155
    unsigned char ignored684[0x780 - 0x684];
    unsigned int uiQueueEnd;                  // 0x780  src: PDB 1.10.155
    unsigned char ignored784[0xeb8 - 0x784];
    unsigned int overflowSize;                // 0xeb8  src: PDB 1.10.155

    bool HasItems();  // src: PDB 1.10.155
};

bool BehaviorGraphCleanupQueue::HasItems() {
    struct RawIndices { unsigned int end; unsigned int start; };
    RawIndices raw = { uiQueueEnd, uiQueueStart };
    signed int start = (signed int)(raw.start & 0x7F);
    signed int end = (signed int)(raw.end & 0x7F);
    signed int count;
    if (end >= start)
        count = end - start;
    else
        count = end - start + 128;
    const bool hasItems = count > 0;
    if (!hasItems) {
        const bool hasOverflow = overflowSize != 0;
        if (!hasOverflow)
            return hasItems != hasOverflow;
    }
    return true;
}
}   // namespace f4m_14171a940

// @f4 0x14171a970
// DoNothingProcessPolicy<`anonymous namespace'::BehaviorGraphQueuePolicy>::HasItems   ideferreddeleter.h:410
namespace f4m_14171a980 {
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems()
{
    return false;
}
}   // namespace f4m_14171a980

// @f4 0x14171a980
// QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,64>::HasItems   ideferreddeleter.h:326
namespace f4m_14171a990 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_14171a990(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_14171a990

// @f4 0x14171aa80
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14171aa90 {
extern unsigned char DAT_145b05800[];
extern void* DAT_145b05780;
void* CleanupQueue_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145b05780 == 0)
    {
        DAT_145b05780 = CleanupQueue_ctor(DAT_145b05800);
    }
}
}   // namespace f4m_14171aa90

// @f4 0x14171aac0
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<Cl   bstsingleton.h:101
namespace f4m_14171aad0 {
extern unsigned char DAT_145b05800[];
extern void* DAT_145b05780;
void* CleanupQueue_ctor(void*);

void BSTSingletonSDMBase_InitSDM_2()
{
    if (DAT_145b05780 == 0)
    {
        DAT_145b05780 = CleanupQueue_ctor(DAT_145b05800);
    }
}
}   // namespace f4m_14171aad0

// @f4 0x14171aaf0
// BSTSingletonSDMBase<BSTSDMTraits<UniqueBehaviorServerHelper,BSTSingletonSDMOpStaticBuffer<UniqueBehaviorServerHelper> > >::InitSDM   bstsingleton.h:101
namespace f4m_14171ab00 {
union SingletonState
{
    volatile uint64_t whole;
    struct
    {
        volatile uint32_t low;
        volatile uint32_t high;
    } parts;
};

extern void* DAT_145b05778;
extern unsigned char DAT_145b05790[];
extern SingletonState DAT_145b05794;
extern volatile uint32_t DAT_145b05798;
extern void* DAT_145b057ac;
extern void* DAT_145b057b8;
extern uint32_t DAT_145b057b4;
extern void* DAT_145b057c8;
extern void* DAT_145b057dc;
extern uint32_t DAT_145b057e4;
extern void* DAT_145b057e8;
extern void* DAT_145b057f8;
extern unsigned char DAT_14382eaf0[];
extern unsigned char DAT_14382eaf4[];

void BSTSingletonSDMBase_InitSDM(void)
{
    if (DAT_145b05778 != 0)
        return;

    void* instance = &DAT_145b05790;
    DAT_145b05778 = instance;
    DAT_145b05794.parts.low = 0;
    DAT_145b05798 = 0;
    uint64_t dead = DAT_145b05794.whole;
    (void)dead;
    uint64_t firstTable = (uint64_t)&DAT_14382eaf0;
    DAT_145b057ac = 0;
    DAT_145b057b8 = (void*)firstTable;
    uint64_t secondTable = (uint64_t)&DAT_14382eaf4;
    DAT_145b057b4 = 0;
    DAT_145b057c8 = 0;
    DAT_145b057dc = 0;
    DAT_145b057e4 = 0;
    DAT_145b057e8 = (void*)secondTable;
    DAT_145b057f8 = 0;
    DAT_145b05778 = instance;
}
}   // namespace f4m_14171ab00

// @f4 0x14171abf0
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_14171ac00 {
// A ring buffer of 128 entries.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown684[0xfc];
    uint32_t head;
    char unknown784[0x734];
    int base;

    int CleanupQueue_ItemCount() const;
};

// The base plus the number of entries queued between tail and head.
int Owner::CleanupQueue_ItemCount() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_14171ac00

// @f4 0x14171ac20
// DoNothingProcessPolicy<`anonymous namespace'::BehaviorGraphQueuePolicy>::ItemCount   ideferreddeleter.h:414
namespace f4m_14171ac30 {
// src: reasoned; a stub that reports no value.
int DoNothingProcessPolicy_ItemCount()
{
    return 0;
}
}   // namespace f4m_14171ac30

// @f4 0x14171ac30
// QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,64>::ItemCount   ideferreddeleter.h:338
namespace f4m_14171ac40 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::QueueWithOverflow_ItemCount() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_14171ac40

// @f4 0x14171ac60
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14171ac70 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b05780;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145b05780) {
        DAT_145b05780->Destroy(false);
        DAT_145b05780 = nullptr;
    }
}
}   // namespace f4m_14171ac70

// @f4 0x14171ac90
// BSTSingletonSDM<UniqueBehaviorServerHelper,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14171aca0 {
// A managed array block owned by the global registry.  The two release
// routines clear the slot count, the entry data and the backing store.
struct ManagedArray {
    uint32_t field00;
    uint32_t count;
    uint8_t  field08[0x18];
    void*    data;
    uint8_t  field28[8];
};

// The global registry holds two such blocks, reached at +0x18 and +0x48.
struct GlobalRegistry {
    uint8_t      field00[0x18];
    ManagedArray entries;
    ManagedArray misc;
};

extern GlobalRegistry* DAT_145b05778;

void BSTScatterTableBase_dtor(ManagedArray* block);
void BSTScatterTableBase_dtor_2(ManagedArray* block);

// Drops the two managed blocks of the global registry and clears the pointer.
// src: reasoned name (global teardown / reset)
void BSTSingletonSDM_KillSDM_2()
{
    GlobalRegistry* registry = DAT_145b05778;
    if (registry) {
        BSTScatterTableBase_dtor(&registry->misc);
        BSTScatterTableBase_dtor_2(&registry->entries);
        DAT_145b05778 = nullptr;
    }
}
}   // namespace f4m_14171aca0

// @f4 0x14171acd0
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<Cl   bstsingleton.h:128
namespace f4m_14171ace0 {
// CleanupQueue<`anonymous_namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145b05780;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145b05780) {
        g_145b05780->~CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145b05780 = nullptr;
    }
}
}   // namespace f4m_14171ace0

// @f4 0x14171ad00
// BSTSingletonSDMBase<BSTSDMTraits<UniqueBehaviorServerHelper,BSTSingletonSDMOpStaticBuffer<UniqueBehaviorServerHelper> > >::KillSDM   bstsingleton.h:128
namespace f4m_14171ad10 {
struct Manager_145b05778 {
    char unk00[0x18];
    char first[0x30];   // 18
    char second[8];     // 48
};

extern Manager_145b05778* DAT_145b05778;

void BSTScatterTableBase_dtor(void* part);
void BSTScatterTableBase_dtor_2(void* part);

// src: reasoned; tears down the global manager two parts and clears the global. Name unknown.
void BSTSingletonSDMBase_KillSDM()
{
    Manager_145b05778* manager = DAT_145b05778;
    if (manager) {
        BSTScatterTableBase_dtor(manager->second);
        BSTScatterTableBase_dtor_2(manager->first);
        DAT_145b05778 = 0;
    }
}
}   // namespace f4m_14171ad10

// @f4 0x14171ae20
// DoNothingPostCleanupPolicy<`anonymous namespace'::BehaviorGraphQueuePolicy>::Pop   ideferreddeleter.h:426
namespace f4m_14171ae30 {
// Always false (a trivial override).
bool DoNothingPostCleanupPolicy_Pop()
{
    return false;
}
}   // namespace f4m_14171ae30

// @f4 0x14171ae30
// QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,64>::Pop   ideferreddeleter.h:294
namespace f4m_14171ae40 {
class hkbBehaviorGraph : public hkReferencedObject {
};

struct BSTSmartPointerHavokRefCount {
    static void Acquire(hkbBehaviorGraph *p) throw() { p->addReference(); }
    static void Release(hkbBehaviorGraph *p) throw() {
        if (p) p->removeReference();
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() { RefCount::Release(_ptr); }
    const BSTSmartPointer &operator=(const BSTSmartPointer &aRhs) throw();
    BSTSmartPointer &operator=(T *apRhs) throw() {
        if (_ptr != apRhs) {
            T *old = _ptr;
            if (apRhs) RefCount::Acquire(apRhs);
            _ptr = apRhs;
            RefCount::Release(old);
        }
        return *this;
    }
    T *_ptr;
};

typedef BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> GraphPtr;

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void *apBlock) const throw();
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page *next;
    };
    Page *head;
    Page **nextLink;
    Page *tail;
    Page *freePages;
    T *pEnd;
    T *pBegin;
    unsigned size;
    char pad[0x78 - 0x34];

    __forceinline void PopFront() throw() {
        pBegin->~T();
        ++pBegin;
        if (pBegin >= head->items + N) {
            Page *n = head->next;
            if (head == tail) {
                pEnd = 0;
                pBegin = 0;
                nextLink = &head;
                tail = 0;
            } else {
                pBegin = reinterpret_cast<T *>(n);
            }
            this->Deallocate(head);
            head = n;
        }
        --size;
    }
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M>
class PtrMultiProdCons {
public:
    T *Next() throw();
    void Add(T *apElement) throw();
    char storage[0x600];
};

template <class T, unsigned N, unsigned M>
class ObjMultiProdCons {
public:
    char items[N * sizeof(T)];
    PtrMultiProdCons<T, N * 2, M> Queue;
    PtrMultiProdCons<T, N * 2, M> FreeQueue;

    __forceinline bool Pop(T &arItem) throw() {
        T *p = Queue.Next();
        if (p) {
            arItem = *p;
            *p = 0;
            FreeQueue.Add(p);
            return true;
        }
        return false;
    }
};
}

template <class T, unsigned N>
class QueueWithOverflow {
public:
    BSTLocklessQueue::ObjMultiProdCons<T, N, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;

    bool Pop(T &arItem) throw();
};

// src: PC_PDB_2019 0x14171ae40
template <>
bool QueueWithOverflow<GraphPtr, 64>::Pop(GraphPtr &arItem) throw() {
    bool popped = false;
    if (ItemQueue.Pop(arItem)) {
        popped = true;
    } else {
        BSAutoLock<BSSpinLock> guard(OverflowLock);
        if (OverflowA.size) {
            arItem = *OverflowA.pBegin;
            OverflowA.PopFront();
            popped = true;
        }
    }
    return popped;
}
}   // namespace f4m_14171ae40

// @f4 0x14171afe0
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_14171aff0 {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back), a second copy. Name unknown.
void CleanupQueue_PostCleanup()
{
    etMemContextS = etMemContextS;
}
}   // namespace f4m_14171aff0

// @f4 0x14171b000
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ProcessNextItem   ideferreddeleter.h:622
namespace f4m_14171b010 {
// Always false (a trivial override).
bool CleanupQueue_ProcessNextItem()
{
    return false;
}
}   // namespace f4m_14171b010

// @f4 0x14171b010
// DoNothingProcessPolicy<`anonymous namespace'::BehaviorGraphQueuePolicy>::ProcessNow   ideferreddeleter.h:398
namespace f4m_14171b020 {
void BSTSmartPointer_op_assign(void*);

int DoNothingProcessPolicy_ProcessNow(void*, void*, void* object)
{
    BSTSmartPointer_op_assign(object);
    return 0;
}
}   // namespace f4m_14171b020

// @f4 0x14171b040
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue   ideferreddeleter.h:567
namespace f4m_14171b050 {
extern __declspec(thread) int etMemContextS;
unsigned char CleanupQueue_CleanNextItem(void*);
bool CleanupQueue_PumpQueue(void* object)
{
    int saved = etMemContextS;
    etMemContextS = 0x7a;
    unsigned char value = CleanupQueue_CleanNextItem(object);
    etMemContextS = saved;
    return value != 0;
}
}   // namespace f4m_14171b050

// @f4 0x14171b0b0
// QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph,BSTSmartPointerHavokRefCount>,64>::Push   ideferreddeleter.h:275
namespace f4m_14171b0c0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next(void* self);
extern "C" void* BSTSmartPointer_op_assign(void* self, const void* other);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(void* self, void* item);
extern "C" void BSTObjectArena_Add(void* self, void* item);
extern "C" void BSSpinLock_Lock(void* self, int a);

struct Cls_14171b0c0 {
    uint8_t unk00[0x200];
    uint8_t unk200[0x600];
    uint8_t unk800[0x600];
    uint8_t unk_e00[8];
    uint8_t unk_e08[8];
};

struct RefCounted_14171b0c0 {
    uint32_t unk00;
    volatile long refCount;
};

extern "C" void QueueWithOverflow_Push(Cls_14171b0c0* self, void* value)
{
    void* item = BSTLocklessQueue_PtrMultiProdCons_Next(self->unk800);
    if (item != nullptr) {
        BSTSmartPointer_op_assign(item, value);
        BSTLocklessQueue_PtrMultiProdCons_Add(self->unk200, item);
        return;
    }
    RefCounted_14171b0c0* rc = reinterpret_cast<RefCounted_14171b0c0*>(self->unk_e00);
    BSSpinLock_Lock(rc, 0);
    BSTObjectArena_Add(self->unk_e08, value);
    if (rc != nullptr) {
        long old = rc->refCount;
        long val = old - 1;
        if (val == 0) {
            rc->unk00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&rc->refCount, 0, old);
        } else {
            _InterlockedDecrement(&rc->refCount);
        }
    }
}
}   // namespace f4m_14171b0c0

// @f4 0x14171b2d0
// CleanupQueue<`anonymous namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_14171b2e0 {
// Returns the fixed value 0x40; what the value means is not known yet.
int CleanupQueue_QueueSize()
{
    return 0x40;
}
}   // namespace f4m_14171b2e0

// @f4 0x14171b2e0
// DoNothingProcessPolicy<`anonymous namespace'::BehaviorGraphQueuePolicy>::QueueSize   ideferreddeleter.h:418
namespace f4m_14171b2f0 {
int DoNothingProcessPolicy_QueueSize()
{
    return 0;
}
}   // namespace f4m_14171b2f0

// @f4 0x14171b510
// BSTHashMapBase<BSTHashMapTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTDefaultScatterTable<hkbBehaviorGraph *,hkbBehaviorGraph *> > >::Remove   bsthashmap.h:238
namespace f4m_14171b520 {
struct UnkTable_14171b520
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14171b520
{
    uint64_t unk00;
    UnkTable_14171b520 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_14171b520* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14171b520* owner, uint64_t* key)
{
    UnkTable_14171b520* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14171b520

// @f4 0x14171b560
// BSTHashMapBase<BSTHashMapTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTDefaultScatterTable<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData> > >::Remove   bsthashmap.h:238
namespace f4m_14171b570 {
struct UnkTable_14171b570
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14171b570
{
    uint64_t unk00;
    UnkTable_14171b570 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_14171b570* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_2(UnkOwner_14171b570* owner, uint64_t* key)
{
    UnkTable_14171b570* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14171b570

// @f4 0x14171b5b0
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:691
namespace f4m_14171b5c0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_14171b5c0

// @f4 0x14171b5d0
// BSTScatterTableKernel<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTSca   bstscattertable.h:691
namespace f4m_14171b5e0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_14171b5e0

// @f4 0x14171b670
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,hkbBehaviorGraph *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1159
namespace f4m_14171b680 {
struct HashMap_14171b680
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashMap_14171b680* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_14171b680* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14171b680

// @f4 0x14171b6c0
// BSTScatterTableBase<BSTScatterTableTraits<hkbBehaviorGraph *,UniqueBehaviorServerHelper::BehaviorGraphData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hkbBehaviorGraph *>,BSTScatt   bstscattertable.h:1159
namespace f4m_14171b6d0 {
struct KeyEntry;

// The key comparison handed to the removal helper; it holds no state.
struct KeyCompare
{
};

// A hash table keyed by pointers.
struct PointerTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    KeyEntry* sentinel;
    uint64_t unk18;
    KeyEntry* entries;

    bool BSTScatterTableBase_RemoveImpl_2(void* const& key);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t data, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(PointerTable* table, KeyEntry* entries, uint32_t hash, void* const& key, KeyCompare* compare);

// Removes the entry for key; returns whether one was found.
bool PointerTable::BSTScatterTableBase_RemoveImpl_2(void* const& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, reinterpret_cast<uint64_t>(key), 0);
    KeyCompare compare;
    return BSTScatterTableKernel_ConditionalRemoveAt(this, entries, hash, key, &compare);
}
}   // namespace f4m_14171b6d0

// @f4 0x142ae1260
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ae1270 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ae1270

// @f4 0x142ae1270
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae1280 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae1280

// @f4 0x142bfc9a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bfc9b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfc9b0
