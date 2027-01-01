#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <type_traits>
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <atomic>
#include <new>
#include <utility>
#include "BSScrapArray.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>

// @f4 0x141da0640
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::Add<bhkNPCollisionObject *>   bstarray.inl:629
namespace f4m_141da0650 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_2(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace f4m_141da0650

// @f4 0x141da06b0
// BSCRC32::CRC<bhkNPCollisionObject *>   bscrc32.h:107
namespace f4m_141da06c0 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141da06c0

// @f4 0x141da06d0
// BSCRC32::CRC<bhkNPCollisionObject *>   bscrc32.h:96
namespace f4m_141da06e0 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_141da06e0

// @f4 0x141da07a0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAlloca   bstscattertable.h:342
namespace f4m_141da07b0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_141da07b0

// @f4 0x141da0920
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:962
namespace f4m_141da0930 {
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

__forceinline void BSFree_141da0930(void* p, bool aligned) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, p, aligned);
}

struct RefObj_141da0930 {
    virtual ~RefObj_141da0930();
    virtual void DeleteThis();
    volatile long refCount;
};

struct ImpactData_141da0930 {
    uint8_t unk00[0x30];
    RefObj_141da0930* obj;
};

struct ScatterEntry_141da0930 {
    void* key;
    ImpactData_141da0930* value;
    ScatterEntry_141da0930* next;
};

struct Deleter_141da0930 {};

struct ScatterTableBase_141da0930 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141da0930* sentinel;
    uint64_t unk18;
    ScatterEntry_141da0930* entries;

    void KillTable(Deleter_141da0930& fn, bool freeMem);
};

// src: PC_PDB_2019 0x141da0930
void ScatterTableBase_141da0930::KillTable(Deleter_141da0930& fn, bool freeMem) {
    ScatterEntry_141da0930* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                ImpactData_141da0930* d = cur->value;
                if (d) {
                    RefObj_141da0930* o = d->obj;
                    if (o) {
                        long c = _InterlockedDecrement(&o->refCount);
                        if (c == 0) {
                            o->DeleteThis();
                        }
                    }
                    BSFree_141da0930(d, true);
                }
                cur->next = 0;
            }
            ++cur;
        }
        if (freeMem) {
            BSFree_141da0930(entries, false);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace f4m_141da0930

// @f4 0x141da0a30
// BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAlloca   bstscattertable.h:438
namespace f4m_141da0a40 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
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
}   // namespace f4m_141da0a40

// @f4 0x141da0ba0
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:1058
namespace f4m_141da0bb0 {
// Owner of the concurrent lookup table.  src: reasoned name — the routine reads a
// table pointer at +0x20 and waits on the owner between lookup attempts.
struct LookupOwner {
    uint8_t pad0[0x20];
    void* table;
};

// Compute a 32-bit hash of the key into out.  src: modding community.
void BSCRC32_GenerateCRC_2(uint32_t* out, void* key, int flags);

// Try one lookup attempt with the given hash; returns true when it succeeds.
// src: reasoned name (callee of BSTScatterTableBase_SetAtImpl).
bool BSTScatterTableKernel_SetAt(void* owner, void* table, uint32_t hash, void* key, uint64_t arg3, uint64_t arg4);

// Wait for the table to become available for another attempt.  src: reasoned name.
void BSTScatterTableBase_Rehash(void* owner);

// Repeatedly try the table lookup for a key, waiting between attempts until it succeeds.
// src: reasoned name (BSTScatterTableBase_SetAtImpl; no RTTI or string binds this address, Q9).
void BSTScatterTableBase_SetAtImpl(LookupOwner* self, void** key, uint64_t arg3, uint64_t arg4)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    uint32_t bucketHash = hash;
    while (!BSTScatterTableKernel_SetAt(self, self->table, bucketHash, key, arg3, arg4))
        BSTScatterTableBase_Rehash(self);
}
}   // namespace f4m_141da0bb0

// @f4 0x141da0c30
// BSVisit::TraverseScenegraphNPCollision<`anonymous namespace'::FindCharacterWorldObjFunctor>   bsnodevisitation.h:284
namespace f4m_141da0c40 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FindCharacterWorldObjFunctor_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FindCharacterWorldObjFunctor_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141da0c40

// @f4 0x141da0fe0
// hknpWorld::setBodyProperty<void *>   hknpworld.inl:431
namespace f4m_141da0ff0 {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct BodyId_14063fbd0 {
    unsigned int value;
    BodyId_14063fbd0() {}
};

struct ThreadSafetyCheck_14063fbd0 {
    uint8_t unk00[8];
};

struct BodyManager_14063fbd0 {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(ThreadSafetyCheck_14063fbd0* check) throw();
void hknpBodyManager_setProperty(BodyManager_14063fbd0* manager, BodyId_14063fbd0 id, unsigned short key, const float& value) throw();

struct World_14063fbd0 {
    uint8_t unk00[0x10];
    BodyManager_14063fbd0 bodyManager;
    ThreadSafetyCheck_14063fbd0 threadSafety;
    void hknpWorld_setBodyProperty(BodyId_14063fbd0 bodyId, unsigned short key, const float& value);
};

struct WriteGuard_14063fbd0 {
    ThreadSafetyCheck_14063fbd0& check;
    WriteGuard_14063fbd0(ThreadSafetyCheck_14063fbd0& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard_14063fbd0() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void World_14063fbd0::hknpWorld_setBodyProperty(BodyId_14063fbd0 bodyId, unsigned short key, const float& value)
{
    WriteGuard_14063fbd0 guard(threadSafety);
    hknpBodyManager_setProperty(&bodyManager, bodyId, key, value);
}
}   // namespace f4m_141da0ff0

// @f4 0x141da1130
// BSScrapArray<hknpBody const *>::BSScrapArray<hknpBody const *>   bsscraparray.inl:35
namespace f4m_141da1140 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSScrapArray_ctor(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_141da1140

// @f4 0x141da11a0
// BSScrapArray<NiPointer<bhkNPCollisionObject> >::BSScrapArray<NiPointer<bhkNPCollisionObject> >   bsscraparray.inl:23
namespace f4m_141da11b0 {
struct InitializedOwner141da11b0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner141da11b0* BSScrapArray_ctor_2(InitializedOwner141da11b0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_141da11b0

// @f4 0x141da11d0
// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141da11e0 {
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
}   // namespace f4m_141da11e0

// @f4 0x141da11f0
// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<bhkCharacterStateChangeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141da1200 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141da1200

// @f4 0x141da1210
// BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141da1220 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141da1220

// @f4 0x141da1230
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::BSTArray<hknpBody const *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141da1240 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSTArray_ctor_4(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_141da1240

// @f4 0x141da12a0
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141da12b0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_5(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_141da12b0

// @f4 0x141da12f0
// BSTEventSource<bhkCharacterMoveFinishEvent>::BSTEventSource<bhkCharacterMoveFinishEvent>   bstevent.h:126
namespace f4m_141da1300 {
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
struct LockedLists141DA1300 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141DA1300();
};

// Starts unlocked with empty lists.
LockedLists141DA1300::LockedLists141DA1300() : flag(false)
{
}
}   // namespace f4m_141da1300

// @f4 0x141da1360
// BSTEventSource<bhkCharacterStateChangeEvent>::BSTEventSource<bhkCharacterStateChangeEvent>   bstevent.h:126
namespace f4m_141da1370 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
};

struct ArraySize
{
    uint32_t count;
};

void BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
void BSTArrayBase_ctor(ArraySize* size);

struct Array
{
    ArrayStorage storage;
    ArraySize size;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

struct UnlockedLockState {};

struct SpinLock
{
    volatile uint32_t owner;
    volatile uint32_t depth;

    SpinLock& operator=(const UnlockedLockState&)
    {
        owner = 0;
        depth = 0;
        return *this;
    }
};

struct WorkLists
{
    SpinLock lock;
    Array pending;
    Array current;
    Array completed;
    bool active;

    WorkLists* BSTEventSource_ctor();
};

WorkLists* WorkLists::BSTEventSource_ctor()
{
    UnlockedLockState unlocked;
    lock = unlocked;
    pending.Array::Array();
    current.Array::Array();
    completed.Array::Array();
    active = false;
    return this;
}
}   // namespace f4m_141da1370

// @f4 0x141da13d0
// BSTEventSource<bhkNonSupportContactEvent>::BSTEventSource<bhkNonSupportContactEvent>   bstevent.h:126
namespace f4m_141da13e0 {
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
struct LockedLists141DA13E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141DA13E0();
};

// Starts unlocked with empty lists.
LockedLists141DA13E0::LockedLists141DA13E0() : flag(false)
{
}
}   // namespace f4m_141da13e0

// @f4 0x141da1a80
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::~BSTArray<hknpBody const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141da1a90 {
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

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141da1a90

// @f4 0x141da1ab0
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::~BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141da1ac0 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class bhkNPCollisionObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};


// BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>
struct NiPointerbhkNPCollisionObjectArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerbhkNPCollisionObjectArray::BSTArray_dtor_5()
{
    if (data) {
        NiPointer<bhkNPCollisionObject>* items = (NiPointer<bhkNPCollisionObject>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<bhkNPCollisionObject>();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_141da1ac0

// @f4 0x141da1ea0
// hkRefPtr<bhkCharacterState>::~hkRefPtr<bhkCharacterState>   hkrefptr.inl:61
namespace f4m_141da1eb0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141da1eb0

// @f4 0x141da1f00
// hkRefPtr<hknpCapsuleShape>::~hkRefPtr<hknpCapsuleShape>   hkrefptr.inl:61
namespace f4m_141da1f10 {
struct FUN_141da1f10_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

// Drops a reference held by the pointer: atomically decrements the low 16-bit count and destroys the object at zero.
void hkRefPtr_dtor_2(FUN_141da1f10_Object** pointer)
{
    FUN_141da1f10_Object* object = *pointer;
    if (object && *((uint16_t*)&object->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = object->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            object->Destroy();
        }
    }
    *pointer = 0;
}
}   // namespace f4m_141da1f10

// @f4 0x141da1f60
// hkRefPtr<hknpCharacterStateManager>::~hkRefPtr<hknpCharacterStateManager>   hkrefptr.inl:61
namespace f4m_141da1f70 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor_3(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141da1f70

// @f4 0x141da1fc0
// hkRefPtr<hknpConvexShape>::~hkRefPtr<hknpConvexShape>   hkrefptr.inl:61
namespace f4m_141da1fd0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor_4(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141da1fd0

// @f4 0x141da2050
// bhkCharacterControllerShapeManager::~bhkCharacterControllerShapeManager
namespace f4m_141da2060 {
struct Res {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void Destroy();
    union { volatile long refs; struct { unsigned short count; unsigned short flags; } parts; };
};
extern void* DAT_146543e80;
inline void Release(Res* r) {
    if (r && r->parts.flags != 0) {
        long old, nv;
        do {
            old = r->refs;
            nv = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&r->refs, nv, old) != old);
        if ((unsigned short)nv == 0) r->Destroy();
    }
}
struct Owner {
    char pad[0x170]; Res* listA[10]; char pad2[0x2e0 - 0x1c0]; Res* listB[10];
    void bhkCharacterControllerShapeManager_dtor();
};
void Owner::bhkCharacterControllerShapeManager_dtor() {
    { Res** p = listB + 10; int i = 9; do { --p; Release(*p); *p = 0; } while (--i >= 0); }
    { Res** p = listA + 10; int i = 9; do { --p; Release(*p); *p = 0; } while (--i >= 0); }
    DAT_146543e80 = 0;
}
}   // namespace f4m_141da2060

// @f4 0x141da21b0
// DamageImpactData::operator new   bhkcharactercontroller.h:135
namespace f4m_141da21c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DamageImpactData_op_new(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141da21c0

// @f4 0x141da2200
// bhkQuadOrientationController::operator new   bhkquadorientationcontroller.h:26
namespace f4m_141da2210 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* bhkQuadOrientationController_op_new(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141da2210

// @f4 0x141da2260
// hknpCharacterState::operator new   hknpcharacterstate.h:49
namespace f4m_141da2270 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpCharacterState_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141da2270

// @f4 0x141da2290
// hknpCharacterStateManager::operator new   hknpcharacterstatemanager.h:25
namespace f4m_141da22a0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpCharacterStateManager_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141da22a0

// @f4 0x141da22c0
// DamageImpactData::operator delete   bhkcharactercontroller.h:135
namespace f4m_141da22d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DamageImpactData_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141da22d0

// @f4 0x141da2340
// bhkCharacterControllerCinfo::operator delete   bhkcharactercontroller.h:171
namespace f4m_141da2350 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkCharacterControllerCinfo_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141da2350

// @f4 0x141da2380
// hknpBSMoveLimitModifier::operator delete   bhkcharactercontroller.h:150
namespace f4m_141da2390 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpBSMoveLimitModifier_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_141da2390

// @f4 0x141da23c0
// hknpCharacterState::operator delete   hknpcharacterstate.h:49
namespace f4m_141da23d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct IndexedObject;

// Per-thread handler reached through the thread's TLS block.
class IndexedObjectHandler
{
public:
    virtual ~IndexedObjectHandler();
    virtual void Unk01();
    virtual void Handle(IndexedObject* object, uint32_t index);
};

struct ThreadBlock
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    IndexedObjectHandler* handler;
};

struct IndexedObject
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t index;

    void hknpCharacterState_op_delete(size_t defaultIndex);
};

// Passes the object to the thread's handler with its own index, or the given one when it has none.
void IndexedObject::hknpCharacterState_op_delete(size_t defaultIndex)
{
    size_t used = defaultIndex;
    if (index != 0xFFFF)
        used = index;
    ThreadBlock* block = static_cast<ThreadBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    block->handler->Handle(this, static_cast<uint32_t>(used));
}
}   // namespace f4m_141da23d0

// @f4 0x141da2410
// hkRefPtr<hknpCapsuleShape>::operator=   hkrefptr.inl:109
namespace f4m_141da2420 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141da2420

// @f4 0x141da2530
// hkRefPtr<hknpConvexShape>::operator=   hkrefptr.inl:109
namespace f4m_141da2540 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_3(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141da2540

// @f4 0x141da2880
// BSContainer::HashMapDeleter<bhkNPCollisionObject *,DamageImpactData *>::operator()   bsthashmaputils.h:36
namespace f4m_141da2890 {
struct Arg2;
class Type1_30;

struct Arg2
{
	char pad00[0x30];
	Type1_30* p30;
};

class Type1_30
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

unsigned int BSContainer_HashMapDeleter_op_call(void*, void*, Arg2* apArg2)
{
	if (apArg2)
	{
	Type1_30* v0 = apArg2->p30;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
	}
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apArg2, true);
	}
	return 1;
}
}   // namespace f4m_141da2890

// @f4 0x141da2a30
// DamageImpactData::`scalar deleting destructor'
namespace f4m_141da2a40 {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// A reference counted object whose Release is the second virtual.
// src: reasoned name
struct RefCounted {
    virtual void Destroy(uint32_t flags);  // slot 0
    virtual void Release();                // slot 1
    volatile long refCount;                // +0x08
};

// The object being destroyed; its payload sits at +0x30.
// src: reasoned name
struct Owned {
    char pad0[0x30];
    RefCounted* payload;  // +0x30
};

// Destroys the object, releasing its payload and freeing the memory.
// src: reasoned name
void* DeleteOwned(Owned* self, uint32_t flags)
{
    RefCounted* payload = self->payload;
    if (payload != NULL) {
        if (_InterlockedDecrement(&payload->refCount) == 0)
            payload->Release();
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, true);
    }
    return self;
}
}   // namespace f4m_141da2a40

// @f4 0x141da2b00
// bhkCharacterControllerCinfo::`scalar deleting destructor'
namespace f4m_141da2b10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharacterControllerCinfo_dtor(void*, int);

void* bhkCharacterControllerCinfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharacterControllerCinfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141da2b10

// @f4 0x141da2b60
// bhkCharacterControllerShapeManager::`scalar deleting destructor'
namespace f4m_141da2b70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharacterControllerShapeManager_dtor(void*, int);

void* bhkCharacterControllerShapeManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkCharacterControllerShapeManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_141da2b70

// @f4 0x141da2bc0
// bhkCharacterState::`scalar deleting destructor'
namespace f4m_141da2bd0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterState; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterState(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141da2bd0

// @f4 0x141da2c20
// bhkCharacterStateClimbing::`scalar deleting destructor'
namespace f4m_141da2c30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter; // hkMemoryRouter thread-local index

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    char m_stackState[0x58];
    hkMemoryAllocator* m_heap;
};

// src: reasoned name (scalar deleting destructor of a Havok referenced object freed to the thread's heap with its
// recorded size)
hkReferencedObject* hkReferencedObject141da2c30_ScalarDeletingDestructor(hkReferencedObject* object, unsigned int flags)
{
    object->hkBaseObject::~hkBaseObject();
    if (flags & 1) {
        int numBytes = object->m_memSizeAndFlags == 0xffff ? sizeof(hkReferencedObject) : object->m_memSizeAndFlags;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(object, numBytes);
    }
    return object;
}
}   // namespace f4m_141da2c30

// @f4 0x141da2c80
// bhkCharacterStateFlying::`scalar deleting destructor'
namespace f4m_141da2c90 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateFlying; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateFlying(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141da2c90

// @f4 0x141da2d30
// hknpBSMoveLimitModifier::`scalar deleting destructor'
namespace f4m_141da2d40 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142cbe828[];
extern uint64_t DAT_1459d6df0;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBSMoveLimitModifier_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  DAT_1459d6df0 = 0;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142cbe828);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141da2d40

// @f4 0x141da2d80
// hknpCharacterState::`scalar deleting destructor'
namespace f4m_141da2d90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141da2d90(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141da2d90

// @f4 0x141da2e70
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141da2e80 {
class BSScrapArrayAllocator {
public:
    void* pAllocator;     // 00
    void* data;           // 08
    uint32_t capacity;    // 10
};
template <class T> class NiPointer { public: T* m_pObject; };
class bhkNPCollisionObject;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    uint32_t AddUninitialized();
};

// src: PC_PDB_2019 0x141da2e80
template <>
uint32_t BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::AddUninitialized() {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
    return BSTArrayBase::AddUninitialized(kFunctor, uiCapacity, sizeof(NiPointer<bhkNPCollisionObject>));
}
}   // namespace f4m_141da2e80

// @f4 0x141da2ed0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141da2ee0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate(uint64_t argument1,uint32_t argument2)
{
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  MemoryManager_Allocate((uint64_t)(DAT_1438cc980), (uint64_t)((uint64_t)argument2 * 0x18), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_141da2ee0

// @f4 0x141da2fe0
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141da2ff0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

void BSScrapArrayAllocator_Deallocate(Object*, unsigned char);

void BSTArray_Clear_3(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m8 != 0)
    {
        if (apArg2 != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1, apArg2);
        }
        apArg1->m18 = 0;
    }
}
}   // namespace f4m_141da2ff0

// @f4 0x141da3010
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141da3020 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSScrapArrayAllocator_Deallocate(Object*);

void BSTArray_Clear_4(Object* apArg1, unsigned char apArg2)
{
    Object2* value7 = (Object2*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object2* value6 = (Object2*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m8;
            int value2 = apArg1->m18;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        if (apArg2 != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1);
        }
        apArg1->m18 = 0;
        value7 = value6;
    }
}
}   // namespace f4m_141da3020

// @f4 0x141da3df0
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141da3e00 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();  // 08
	void DecRefCount()
	{
		if (_InterlockedDecrement(&m_uiRefCount) == 0)
			DeleteThis();
	}
	long m_uiRefCount;  // 08
};

template <class T> class NiPointer
{
public:
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	T* m_pObject;
};

class bhkNPCollisionObject : public NiRefObject {};

class BSScrapArrayAllocator
{
public:
	void* pScrapHeap;  // 00
	void* pData;       // 08
	uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
	void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
	uint32_t uiSize;
};

// src: PC_PDB_2019 0x141da3e00
template <>
void BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
	NiPointer<bhkNPCollisionObject>* pItem = static_cast<NiPointer<bhkNPCollisionObject>*>(pData) + aiStartIndex;
	if (aiCount) {
		size_t i = aiCount;
		do {
			pItem->~NiPointer<bhkNPCollisionObject>();
			++pItem;
		} while (--i);
	}
}
}   // namespace f4m_141da3e00

// @f4 0x141da3ec0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAlloca   bstscattertable.h:301
namespace f4m_141da3ed0 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141da3ed0

// @f4 0x141da3f40
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:1133
namespace f4m_141da3f50 {
void BSCRC32_GenerateCRC_2(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_141da3f50

// @f4 0x141da4470
// BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAlloca   bstscattertable.h:236
namespace f4m_141da4480 {
template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;   // 10
};
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType EntryType;
    EntryType* GetNewEntry(EntryType* apTable);
    uint32_t uiPad0;        // 00
    uint32_t uiSize;        // 04
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;    // 0c
};
class bhkNPCollisionObject;
struct DamageImpactData;
typedef BSTScatterTableTraits<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage> >, 8> ImpactTraits;

// src: PC_PDB_2019 0x141da4480
template <>
ImpactTraits::EntryType* BSTScatterTableKernel<ImpactTraits>::GetNewEntry(EntryType* apTable) {
    EntryType* pEntry = 0;
    if (uiFree != 0) {
        const uint32_t uiMask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & uiMask;
            EntryType* p = &apTable[uiLastFree];
            if (!p->pNext)
                pEntry = p;
        } while (!pEntry);
        --uiFree;
    }
    return pEntry;
}
}   // namespace f4m_141da4480

// @f4 0x141da4870
// BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>::Hash   bstscattertable.h:1634
namespace f4m_141da4880 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141da4880

// @f4 0x141da48f0
// BSTSingletonSDM<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141da4900 {
extern unsigned char DAT_146543ea0[];
extern void* DAT_146543e80;
void* bhkCharacterControllerShapeManager_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_146543e80 == 0)
    {
        DAT_146543e80 = bhkCharacterControllerShapeManager_ctor(DAT_146543ea0);
    }
}
}   // namespace f4m_141da4900

// @f4 0x141da4950
// BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_141da4960 {
extern unsigned char DAT_146543ea0[];
extern void* DAT_146543e80;
void* bhkCharacterControllerShapeManager_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_146543e80 == 0)
    {
        DAT_146543e80 = bhkCharacterControllerShapeManager_ctor(DAT_146543ea0);
    }
}
}   // namespace f4m_141da4960

// @f4 0x141da49b0
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141da49c0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void*, void*, int, int);

void BSTArray_InitialReserve(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    BSTArrayBase_InitialReserve(&apArg1->m18, &tmp, apArg2, 8);
}
}   // namespace f4m_141da49c0

// @f4 0x141da4a40
// BSTSingletonSDM<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141da4a50 {
extern void* DAT_146543e80;
void bhkCharacterControllerShapeManager_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_146543e80 != 0)
    {
        bhkCharacterControllerShapeManager_dtor(DAT_146543e80);
        DAT_146543e80 = 0;
    }
}
}   // namespace f4m_141da4a50

// @f4 0x141da4a70
// BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager,BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_141da4a80 {
extern void* DAT_146543e80;
void bhkCharacterControllerShapeManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_146543e80 != 0)
    {
        bhkCharacterControllerShapeManager_dtor(DAT_146543e80);
        DAT_146543e80 = 0;
    }
}
}   // namespace f4m_141da4a80

// @f4 0x141da4ab0
// bhkCharacterControllerCinfo::QAVObject   bhkcharactercontroller.h:294
namespace f4m_141da4ac0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *bhkCharacterControllerCinfo_QAVObject();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::bhkCharacterControllerCinfo_QAVObject()
{
    return form;
}
}   // namespace f4m_141da4ac0

// @f4 0x141da4ac0
// bhkCharacterControllerCinfo::QAcrobatics   bhkcharactercontroller.h:204
namespace f4m_141da4ad0 {
// Unknown class; bhkCharacterControllerCinfo_QAcrobatics returns the float stored at offset 0x20.  src: placeholder
struct Unk_140563960
{
    int   unk00;
    int   unk04;
    int   unk08;
    int   unk0C;
    int   unk10;
    int   unk14;
    int   unk18;
    int   unk1C;
    float unk20;
};

float bhkCharacterControllerCinfo_QAcrobatics(Unk_140563960* object)
{
    return object->unk20;
}
}   // namespace f4m_141da4ad0

// @f4 0x141da4ad0
// bhkCharacterController::QActorHeight   bhkcharactercontroller.inl:16
namespace f4m_141da4ae0 {
struct Object;

struct Object
{
    uint8_t pad0[0x348];
    float m348; // +0x348
};


float bhkCharacterController_QActorHeight(Object* apArg1)
{
    return apArg1->m348;
}
}   // namespace f4m_141da4ae0

// @f4 0x141da4ae0
// bhkCharacterControllerCinfo::QActorHeight   bhkcharactercontroller.h:320
namespace f4m_141da4af0 {
struct Record_141da4af0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    float value;
};
float bhkCharacterControllerCinfo_QActorHeight(const Record_141da4af0* record)
{
    return record->value;
}
}   // namespace f4m_141da4af0

// @f4 0x141da4af0
// BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::QBuffer   bstsingleton.h:212
namespace f4m_141da4b00 {
extern unsigned char DAT_146543ea0[];

void* BSTSingletonSDMOpStaticBuffer_QBuffer()
{
    return DAT_146543ea0;
}
}   // namespace f4m_141da4b00

// @f4 0x141da4b00
// BSTSingletonSDMOpStaticBuffer<hknpBSMoveLimitModifier>::QBuffer   bstsingleton.h:212
namespace f4m_141da4b10 {
extern unsigned char DAT_146543e90[];

void* BSTSingletonSDMOpStaticBuffer_QBuffer_2()
{
    return DAT_146543e90;
}
}   // namespace f4m_141da4b10

// @f4 0x141da4b10
// bhkCharacterController::QBumpedForce   bhkcharactercontroller.inl:116
namespace f4m_141da4b20 {
struct Object;

struct Object
{
    uint8_t pad0[0x398];
    float m398; // +0x398
};


float bhkCharacterController_QBumpedForce(Object* apArg1)
{
    return apArg1->m398;
}
}   // namespace f4m_141da4b20

// @f4 0x141da4b30
// bhkCharacterController::QBumperMaterial   bhkcharactercontroller.h:930
namespace f4m_141da4b40 {
extern unsigned int bhkCharacterController_uiBumperMaterialIDS;
unsigned int bhkCharacterController_QBumperMaterial()
{
    return bhkCharacterController_uiBumperMaterialIDS;
}
}   // namespace f4m_141da4b40

// @f4 0x141da4b40
// bhkCharacterControllerCinfo::QCalculateRotationCenter   bhkcharactercontroller.h:325
namespace f4m_141da4b50 {
struct Object;

struct Object
{
    uint8_t pad0[0x97];
    unsigned char m97; // +0x97
};


int bhkCharacterControllerCinfo_QCalculateRotationCenter(Object* apArg1)
{
    return apArg1->m97;
}
}   // namespace f4m_141da4b50

// @f4 0x141da4b50
// bhkCharacterControllerCinfo::QCenter   bhkcharactercontroller.h:316
namespace f4m_141da4b60 {
// Object whose stored float this getter returns; fields named at their offsets.
struct Unk42B310 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float unk48;
    float unk4c;
    float unk50;
};

static_assert(offsetof(Unk42B310, unk50) == 0x50, "field offset");

// Returns the float stored at offset 0x50.
float bhkCharacterControllerCinfo_QCenter(const Unk42B310* obj)
{
    return obj->unk50;
}
}   // namespace f4m_141da4b60

// @f4 0x141da4b60
// BSTHashMapBase<BSTHashMapTraits<unsigned int,float,BSTDefaultScatterTable<unsigned int,float> > >::QContainsKey   bsthashmap.h:216
namespace f4m_141da4b70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl(void*);

void BSTHashMapBase_QContainsKey(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl(&apArg1->m8);
}
}   // namespace f4m_141da4b70

// @f4 0x141da4b70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:360
namespace f4m_141da4b80 {
struct BSTScatterTableEntryUnsignedFloat {
    uint32_t key;
    uint32_t pad04;
    BSTScatterTableEntryUnsignedFloat* next;
};

struct BSTScatterTableKernelUnsignedFloat {
    uint8_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntryUnsignedFloat* pTerminator;

    bool QContainsKey(BSTScatterTableEntryUnsignedFloat const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x141da4b80
bool BSTScatterTableKernelUnsignedFloat::QContainsKey(BSTScatterTableEntryUnsignedFloat const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntryUnsignedFloat const* result = 0;
    if (apTable) {
        BSTScatterTableEntryUnsignedFloat const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_141da4b80

// @f4 0x141da4bc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1138
namespace f4m_141da4bd0 {
extern "C" void BSCRC32_GenerateCRC_3(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry_uint_float_8 {
    uint32_t key;
    float value;
    BSTScatterTableEntry_uint_float_8* next;
};

struct BSTScatterTableBase_uint_float_8 {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    BSTScatterTableEntry_uint_float_8* sentinel;
    uint8_t pad18[8];
    BSTScatterTableEntry_uint_float_8* pTable;

    bool QContainsKeyImpl(const uint32_t& aKey) const;
};

// src: PC_PDB_2019 0x141da4bd0
bool BSTScatterTableBase_uint_float_8::QContainsKeyImpl(const uint32_t& aKey) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_3(&hash, aKey, 0);
    BSTScatterTableEntry_uint_float_8* result = nullptr;
    if (pTable) {
        BSTScatterTableEntry_uint_float_8* entry = pTable + ((capacity - 1) & hash);
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_141da4bd0

// @f4 0x141da4e00
// bhkCharacterController::QUseZ   bhkcharactercontroller.h:620
namespace f4m_141da4e10 {
// src: PC_PDB_2019 0x141da4e10
// bhkCharacterController::QUseZ

class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
        STATE_DEFAULT = 0,
        STATE_QUERY = 4,
        STATE_LAST = 6
    };
};

class hknpCharacterContext
{
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

class bhkCharacterController
{
public:
    bool QUseZ() const;

private:
    unsigned char m_state[0x2A0];
    hknpCharacterContext Context;   // 0x2A0
};

bool bhkCharacterController::QUseZ() const
{
    const hknpCharacterState::hknpCharacterStateType state = Context.getState();
    return state >= hknpCharacterState::STATE_QUERY && state <= hknpCharacterState::STATE_LAST;
}
}   // namespace f4m_141da4e10

// @f4 0x141da4e20
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:916
namespace f4m_141da4e30 {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class bhkNPCollisionObject;

// src: PC_PDB_2019
struct DamageImpactData;

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};



// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject*>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x141da4e30
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace f4m_141da4e30

// @f4 0x141da4f30
// BSTHashMapBase<BSTHashMapTraits<unsigned int,float,BSTDefaultScatterTable<unsigned int,float> > >::RemoveAt   bsthashmap.h:410
namespace f4m_141da4f40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_RemoveAtImpl(void*, void*);

void* BSTHashMapBase_RemoveAt(Object* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl(&apArg1->m8, apArg2);
    return apArg2;
}
}   // namespace f4m_141da4f40

// @f4 0x141da4f70
// BSTArray<NiPointer<bhkNPCollisionObject>,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141da4f80 {
extern "C" bool BSTArrayBase_SetAllocSize(void* self, void* functor, unsigned int n, unsigned int allocSize, unsigned int elemSize);
extern "C" char DAT_142c49db8;

struct Functor
{
    void* m_vtable;
    void* m_owner;
};

class BSTArray
{
public:
    bool SetAllocSize(unsigned int allocSize);
    char m_pad[0x10];
    unsigned int m_size;
};

// src: PC_PDB_2019 0x141da4f80
bool BSTArray::SetAllocSize(unsigned int allocSize)
{
    unsigned int n = m_size;
    void* vt = &DAT_142c49db8;
    Functor f;
    f.m_vtable = vt;
    f.m_owner = this;
    return BSTArrayBase_SetAllocSize((char*)this + 0x18, &f, n, allocSize, 8);
}
}   // namespace f4m_141da4f80

// @f4 0x141da4fc0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAlloca   bstscattertable.h:370
namespace f4m_141da4fd0 {
struct ScatterEntry_141da4fd0 {
    uint64_t key;
    uint8_t val[8];
    ScatterEntry_141da4fd0* next;
};

struct ScatterTable_141da4fd0;
extern ScatterEntry_141da4fd0* BSTScatterTableKernel_GetNewEntry(ScatterTable_141da4fd0* table, ScatterEntry_141da4fd0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141da4fd0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141da4fd0* sentinel;

    bool SetAt(ScatterEntry_141da4fd0* entries, uint32_t hash, ScatterEntry_141da4fd0* srcEntry);
};

// src: PC_PDB_2019 0x141da4fd0
bool ScatterTable_141da4fd0::SetAt(ScatterEntry_141da4fd0* entries, uint32_t hash, ScatterEntry_141da4fd0* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_141da4fd0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_141da4fd0), srcEntry, sizeof(ScatterEntry_141da4fd0));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141da4fd0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
            ScatterEntry_141da4fd0* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_141da4fd0), srcEntry, sizeof(ScatterEntry_141da4fd0));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_141da4fd0), entry, sizeof(ScatterEntry_141da4fd0));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_141da4fd0), srcEntry, sizeof(ScatterEntry_141da4fd0));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141da4fd0

// @f4 0x141da5110
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:1077
namespace f4m_141da5120 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash();  // grows the table
    void BSTScatterTableBase_SetAtImpl_2(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_2(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_141da5120

// @f4 0x141da5280
// hkArrayBase<hknpBSMaterial>::_pushBack   hkarray.inl:274
namespace f4m_141da5290 {
extern void* DAT_142e425a8;

void hkArrayUtil_reserveMore(void* lock, void* owner, uint32_t size);

struct hknpBSMaterialEntry_141da5290 {
    void* vtable;                      
    uint32_t flags;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
    uint32_t unk18;                    
};

struct hknpBSMaterialTable_141da5290 {
    void* entries;                     
    int32_t count;                     
    uint32_t capacityBits;             
};

struct hknpBSMaterialSource_141da5290 {
    uint32_t unk00;                    
    uint32_t unk04;                    
    uint32_t unk08;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
};

void hkArrayBase_pushBack(hknpBSMaterialTable_141da5290* table, void* lock, hknpBSMaterialSource_141da5290* source)
{
    if (table->count == (int32_t)(table->capacityBits & 0x3fffffff)) {
        hkArrayUtil_reserveMore(lock, table, 0x18);
    }

    int64_t index = (int64_t)table->count;
    hknpBSMaterialEntry_141da5290* entry =
        (hknpBSMaterialEntry_141da5290*)((char*)table->entries + index * 24);
    if (entry != 0) {
        entry->flags = 0xffff0001;
        entry->vtable = &DAT_142e425a8;
        entry->unk10 = source->unk10;
        entry->unk14 = source->unk14;
    }
    table->count++;
}
}   // namespace f4m_141da5290

// @f4 0x141da5500
// hknpCharacterState::enterState   hknpcharacterstate.h:61
namespace f4m_141da5510 {
// Empty stub: returns immediately without touching any state.
void hknpCharacterState_enterState() {
}
}   // namespace f4m_141da5510

// @f4 0x141da5520
// hknpCharacterState::leaveState   hknpcharacterstate.h:64
namespace f4m_141da5530 {
// Empty stub: returns immediately without touching any state.
void hknpCharacterState_leaveState() {
}
}   // namespace f4m_141da5530

// @f4 0x141da5530
// hkArray<hknpBSMaterial,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141da5540 {
extern void* hkContainerHeapAllocator_s_alloc;
extern void* DAT_142e425a8;

void hkArrayUtil_reserveMore(void* lock, void* owner, uint32_t size);

struct hknpBSMaterialEntry_141da5540 {
    void* vtable;                      
    uint32_t flags;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
    uint32_t unk18;                    
};

struct hknpBSMaterialTable_141da5540 {
    void* entries;                     
    int32_t count;                     
    uint32_t capacityBits;             
};

struct hknpBSMaterialSource_141da5540 {
    uint32_t unk00;                    
    uint32_t unk04;                    
    uint32_t unk08;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
};

void hkArray_pushBack(hknpBSMaterialTable_141da5540* table, hknpBSMaterialSource_141da5540* source)
{
    if (table->count == (int32_t)(table->capacityBits & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, table, 0x18);
    }

    int64_t index = (int64_t)table->count;
    hknpBSMaterialEntry_141da5540* entry =
        (hknpBSMaterialEntry_141da5540*)((char*)table->entries + index * 24);
    if (entry != 0) {
        entry->flags = 0xffff0001;
        entry->vtable = &DAT_142e425a8;
        entry->unk10 = source->unk10;
        entry->unk14 = source->unk14;
    }
    table->count++;
}
}   // namespace f4m_141da5540

// @f4 0x141da55b0
// hkRefPtr<bhkCharacterState>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141da55c0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141da55c0
