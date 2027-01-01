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

// @f4 0x141da0860
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:962
namespace f4m_141da0870 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141da0870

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

// @f4 0x141da19c0
// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141da19d0 {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBhkCharacterMoveFinishEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141da19d0

// @f4 0x141da1a00
// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<bhkCharacterStateChangeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141da1a10 {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBhkCharacterStateChangeEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141da1a10

// @f4 0x141da1a40
// BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141da1a50 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBhkNonSupportContactEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141da1a50

// @f4 0x141da1b30
// BSTEventSource<bhkCharacterMoveFinishEvent>::~BSTEventSource<bhkCharacterMoveFinishEvent>
namespace f4m_141da1b40 {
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
}   // namespace f4m_141da1b40

// @f4 0x141da1bd0
// BSTEventSource<bhkCharacterStateChangeEvent>::~BSTEventSource<bhkCharacterStateChangeEvent>
namespace f4m_141da1be0 {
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
    void DestroyArrays();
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

void ObjectStub::DestroyArrays()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_141da1be0

// @f4 0x141da1c70
// BSTEventSource<bhkNonSupportContactEvent>::~BSTEventSource<bhkNonSupportContactEvent>
namespace f4m_141da1c80 {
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
void BSTEventSource_dtor_2(Object* object) {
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
}   // namespace f4m_141da1c80

// @f4 0x141da1d40
// BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAllocato   bstscattertable.h:1024
namespace f4m_141da1d50 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141da1d50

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

// @f4 0x141da2300
// bhkCharacterController::operator delete   bhkcharactercontroller.h:474
namespace f4m_141da2310 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkCharacterController_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141da2310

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

// @f4 0x141da29e0
// BSTScatterTableEntry<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141da29f0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141da29f0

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

// @f4 0x141da2f80
// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141da2f90 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_141da2f90

// @f4 0x141da2fb0
// BSTArray<BSTEventSink<bhkNonSupportContactEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141da2fc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void BSTArrayHeapAllocator_Deallocate(Object*, unsigned char);

void BSTArray_Clear_2(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m0 != 0)
    {
        if (apArg2 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1, apArg2);
        }
        apArg1->m10 = 0;
    }
}
}   // namespace f4m_141da2fc0

// @f4 0x141da3d70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141da3d80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_141da3d80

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

// @f4 0x141da4aa0
// BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *,DamageImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>,BSTScatterTableHeapAlloca   bstscattertable.h:148
namespace f4m_141da4ab0 {
// Empty stub: returns immediately without touching any state.
void BSTScatterTableKernel_NoOpFunctor() {
}
}   // namespace f4m_141da4ab0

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

// @f4 0x141da4b20
// `anonymous namespace'::FindCharacterWorldObjFunctor::QBumper   bhkcharactercontroller.cpp:673
namespace f4m_141da4b30 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FindCharacterWorldObjFunctor_QBumper();
};

// FindCharacterWorldObjFunctor_QBumper: returns the pointer stored at offset 0x20 of the object.
void * Object20::FindCharacterWorldObjFunctor_QBumper()
{
    return this->unk20;
}
}   // namespace f4m_141da4b30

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

// @f4 0x142af7b30
// `dynamic initializer for 'bhkCharacterController::bUseCharacterRBS''   bhkcharactercontroller.cpp:1213
namespace f4m_142af7b40 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting bhkCharacterController_bUseCharacterRBS;   // INISetting "bUseCharacterRB:HAVOK"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bUseCharacterRBS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCharacterRB:HAVOK": registers it with the INISettingCollection.
// src: STRING "bUseCharacterRB:HAVOK" (the key of the setting at bhkCharacterController_bUseCharacterRBS)
void InitINISetting_bUseCharacterRB_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bhkCharacterController_bUseCharacterRBS);
    etMemContextS = uiSaved;
    atexit_f(destroy_bUseCharacterRBS);
}
}   // namespace f4m_142af7b40

// @f4 0x142af7c20
// `anonymous namespace'::`dynamic initializer for 'bAllowCharacterBumper''   bhkcharactercontroller.cpp:715
namespace f4m_142af7c30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143853300;   // INISetting "bAllowCharacterBumper:HAVOK"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bAllowCharacterBumper();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAllowCharacterBumper:HAVOK": registers it with the INISettingCollection.
// src: STRING "bAllowCharacterBumper:HAVOK" (the key of the setting at DAT_143853300)
void InitINISetting_bAllowCharacterBumper_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143853300);
    etMemContextS = uiSaved;
    atexit_f(destroy_bAllowCharacterBumper);
}
}   // namespace f4m_142af7c30

// @f4 0x142bfff10
// `dynamic atexit destructor for 'bhkCharacterController::bUseCharacterRBS''
namespace f4m_142bfff20 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* bhkCharacterController_bUseCharacterRBS;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseCharacterRB:HAVOK" (the key of the setting at bhkCharacterController_bUseCharacterRBS)
void DestroyINISetting_bUseCharacterRB_HAVOK()
{
	bhkCharacterController_bUseCharacterRBS = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bhkCharacterController_bUseCharacterRBS));
	Setting_dtor(&bhkCharacterController_bUseCharacterRBS);
}
}   // namespace f4m_142bfff20

// @f4 0x142bfff50
// `dynamic atexit destructor for 'bhkCharacterController::fCharControllerWarpDistSqr''
namespace f4m_142bfff60 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* bhkCharacterController_fCharControllerWarpDistSqr;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fCharControllerWarpDistSqr:HAVOK" (the key of the setting at bhkCharacterController_fCharControllerWarpDistSqr)
void DestroyINISetting_fCharControllerWarpDistSqr_HAVOK()
{
	bhkCharacterController_fCharControllerWarpDistSqr = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&bhkCharacterController_fCharControllerWarpDistSqr));
	Setting_dtor(&bhkCharacterController_fCharControllerWarpDistSqr);
}
}   // namespace f4m_142bfff60

// @f4 0x142c00000
// `anonymous namespace'::`dynamic atexit destructor for 'bAllowCharacterBumper''
namespace f4m_142c00010 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143853300;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAllowCharacterBumper:HAVOK" (the key of the setting at DAT_143853300)
void DestroyINISetting_bAllowCharacterBumper_HAVOK()
{
	DAT_143853300 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143853300));
	Setting_dtor(&DAT_143853300);
}
}   // namespace f4m_142c00010

// @f4 0x142c00040
// `anonymous namespace'::`dynamic atexit destructor for 'fGoodPosCastCheckDepthS''
namespace f4m_142c00050 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143853330;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fGoodPosCastCheckDepth:HAVOK" (the key of the setting at DAT_143853330)
void DestroyINISetting_fGoodPosCastCheckDepth_HAVOK()
{
	DAT_143853330 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143853330));
	Setting_dtor(&DAT_143853330);
}
}   // namespace f4m_142c00050

// @f4 0x142c00080
// `anonymous namespace'::`dynamic atexit destructor for 'fGoodPosCheckDepthS''
namespace f4m_142c00090 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143853318;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fGoodPosCheckDepth:HAVOK" (the key of the setting at DAT_143853318)
void DestroyINISetting_fGoodPosCheckDepth_HAVOK()
{
	DAT_143853318 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143853318));
	Setting_dtor(&DAT_143853318);
}
}   // namespace f4m_142c00090

// @f4 0x142c000c0
// `anonymous namespace'::`dynamic atexit destructor for 'fStepHeightModifier''
namespace f4m_142c000d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143853348;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fStepHeightModifier:HAVOK" (the key of the setting at DAT_143853348)
void DestroyINISetting_fStepHeightModifier_HAVOK()
{
	DAT_143853348 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143853348));
	Setting_dtor(&DAT_143853348);
}
}   // namespace f4m_142c000d0
