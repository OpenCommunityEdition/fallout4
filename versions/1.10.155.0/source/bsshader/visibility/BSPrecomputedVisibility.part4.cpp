#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <memory>
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x1427b1140
// AddUnique<Umbra::Tome const *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_1427b1150 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_f(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_1427b1150

// @f4 0x1427b11f0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:606
namespace f4m_1427b1200 {
struct ScatterTableEntry1427b1200
{
    uint64_t key;
    ScatterTableEntry1427b1200* next;
};

struct ScatterTable1427b1200
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1427b1200* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_1427b1200(ScatterTable1427b1200* table, ScatterTableEntry1427b1200* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1427b1200* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1427b1200* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1427b1200* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1427b1200

// @f4 0x1427b19e0
// Find<Umbra::Tome const *,ArrayEqualFunctor<Umbra::Tome const *,Umbra::Tome const *>,BSScrapArrayAllocator,Umbra::Tome const *>   bstarrayalg.h:197
namespace f4m_1427b19f0 {
int32_t Find_f(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1427b19f0

// @f4 0x1427b1a30
// Find<Umbra::Tome const *,BSScrapArrayAllocator,Umbra::Tome const *>   bstarrayalg.h:220
namespace f4m_1427b1a40 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_2(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1427b1a40

// @f4 0x1427b2c60
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:962
namespace f4m_1427b2c70 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1427b2c70

// @f4 0x1427b31d0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:438
namespace f4m_1427b31e0 {
struct ScatterEntry_1427b31e0 {
    uint64_t key;
    ScatterEntry_1427b31e0* next;

    ScatterEntry_1427b31e0(const uint64_t& newKey, ScatterEntry_1427b31e0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1427b31e0;
extern ScatterEntry_1427b31e0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1427b31e0* table, ScatterEntry_1427b31e0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1427b31e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427b31e0* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_1427b31e0* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_1427b31e0::InsertEntry(ScatterEntry_1427b31e0* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427b31e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427b31e0(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427b31e0* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1427b31e0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1427b31e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1427b31e0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427b31e0), entry, sizeof(ScatterEntry_1427b31e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1427b31e0(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427b31e0

// @f4 0x1427b3300
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1058
namespace f4m_1427b3310 {
struct HashPolicy;
struct EqualityPolicy;

struct HashEntry
{
    uintptr_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* result, uintptr_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uintptr_t& key,
                   const HashPolicy* hashPolicy, const EqualityPolicy* equalityPolicy);
void BSTScatterTableBase_Rehash_2(HashTable* table);

void BSTScatterTableBase_SetAtImpl(HashTable* table, const uintptr_t& key, const HashPolicy* hashPolicy,
                   const EqualityPolicy* equalityPolicy)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, hashPolicy, equalityPolicy))
        BSTScatterTableBase_Rehash_2(table);
}
}   // namespace f4m_1427b3310

// @f4 0x1427b3650
// BSScrapArray<Umbra::Tome const *>::BSScrapArray<Umbra::Tome const *>   bsscraparray.inl:23
namespace f4m_1427b3660 {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSScrapArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSScrapArray_ctor()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_1427b3660

// @f4 0x1427b3680
// BSScrapArray<Umbra::Vector3>::BSScrapArray<Umbra::Vector3>   bsscraparray.inl:35
namespace f4m_1427b3690 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<Umbra::Vector3>: a BSTArray<Umbra::Vector3, BSScrapArrayAllocator>.
class Umbra_Vector3ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Umbra_Vector3ScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Umbra_Vector3ScrapArray* Umbra_Vector3ScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 12  /* sizeof(Umbra::Vector3) */);
    return this;
}
}   // namespace f4m_1427b3690

// @f4 0x1427b36f0
// BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>::BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1427b3700 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1427b3700

// @f4 0x1427b3720
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1427b3730 {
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
}   // namespace f4m_1427b3730

// @f4 0x1427b3740
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTArrayHeapAllocator>::BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTA   bstarray.inl:43
namespace f4m_1427b3750 {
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
}   // namespace f4m_1427b3750

// @f4 0x1427b3760
// BSTArray<Umbra::Vector3,BSScrapArrayAllocator>::BSTArray<Umbra::Vector3,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1427b3770 {
extern const void* const DAT_142c49db8[];
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayForCByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {DAT_142c49db8, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0xc);
    return fields;
}
}   // namespace f4m_1427b3770

// @f4 0x1427b3be0
// BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>::~BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1427b3bf0 {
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
}   // namespace f4m_1427b3bf0

// @f4 0x1427b3c50
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTArrayHeapAllocator>::~BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BST   bstarray.inl:155
namespace f4m_1427b3c60 {
struct RefBase_1427b3c60 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1427b3c60 { RefBase_1427b3c60* obj; uint64_t unk08; };

struct ScrapArr_1427b3c60 {
    Elem_1427b3c60* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1427b3c60::BSTArray_dtor() {
    Elem_1427b3c60* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1427b3c60

// @f4 0x1427b3cc0
// BSTArray<Umbra::Vector3,BSScrapArrayAllocator>::~BSTArray<Umbra::Vector3,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1427b3cd0 {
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
}   // namespace f4m_1427b3cd0

// @f4 0x1427b3d40
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1024
namespace f4m_1427b3d50 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1427b3d50

// @f4 0x1427b3e90
// BSTSmartPointer<BSPrecomputedVisibility::TomeCollection,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSPrecomputedVisibility::TomeCollection,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1427b3ea0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSPrecomputedVisibility_TomeCollection_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSPrecomputedVisibility_TomeCollection_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1427b3ea0

// @f4 0x1427b41a0
// BSTSmartPointer<BSPrecomputedVisibility::TomeCollection,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1427b41b0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void BSPrecomputedVisibility_TomeCollection_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSPrecomputedVisibility_TomeCollection_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_1427b41b0

// @f4 0x1427b4220
// BSTSmartPointer<BSPrecomputedVisibility::TomeCollection,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1427b4230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSPrecomputedVisibility_TomeCollection_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSPrecomputedVisibility_TomeCollection_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1427b4230

// @f4 0x1427b4290
// NiPointer<BSPrecomputedVisibility::MultiCellVisibilityData::TomeCollectionBuildTask>::operator=   nismartpointer.h:155
namespace f4m_1427b42a0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1427b42a0

// @f4 0x1427b4ae0
// BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1427b4af0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_2(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1427b4af0

// @f4 0x1427b4b40
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1427b4b50 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned int u8;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned int u8;
	char pad0c[0x4];
};

struct Type3_0
{
	volatile long u0;
};



unsigned int BSTArray_Add_3(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u0);
	}
	v2->u8 = apArg1->u8;
	}
	}
	return v1;
}
}   // namespace f4m_1427b4b50

// @f4 0x1427b4bc0
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_1427b4bd0 {
// BSPrecomputedVisibility::CellVisibilityDataRecord  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct CellVisibilityDataRecord {
    CellVisibilityDataRecord() : data(0) {}

    void* data;  // src: reasoned (cleared by the constructor)
    uint64_t unset08;  // src: reasoned (not set by the constructor)
};

// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>
struct CellVisibilityDataRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t CellVisibilityDataRecordArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CellVisibilityDataRecord));
    if (index != (uint32_t)-1) {
        new (&static_cast<CellVisibilityDataRecord*>(data)[index]) CellVisibilityDataRecord;
    }
    return index;
}
}   // namespace f4m_1427b4bd0

// @f4 0x1427b4c10
// BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1427b4c20 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_4(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1427b4c20

// @f4 0x1427b4c80
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1427b4c90 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	Type3_0* p0;
	unsigned char u8;
};

struct Elem2_0
{
	Type3_0* p0;
	unsigned char u8;
	char pad09[0x7];
};

struct Type3_0
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int BSTArray_Add_5(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = apArg1->p0;
	Type3_0* v3 = (Type3_0*)apArg1->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p0 = v3;
	v2->u8 = (unsigned char)apArg1->u8;
	}
	}
	return v1;
}
}   // namespace f4m_1427b4c90

// @f4 0x1427b4d00
// BSTArray<Umbra::Vector3,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1427b4d10 {
// Umbra::Vector3
struct Umbra_Vector3 {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<Umbra::Vector3, BSScrapArrayAllocator>
struct Umbra_Vector3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const Umbra_Vector3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Umbra_Vector3ArrayScrap::Add(const Umbra_Vector3& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Umbra_Vector3));
    if (index != (uint32_t)-1) {
        new (&static_cast<Umbra_Vector3*>(data)[index]) Umbra_Vector3(item);
    }
    return index;
}
}   // namespace f4m_1427b4d10

// @f4 0x1427b4d80
// BSTArray<Umbra::Vector3,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1427b4d90 {
// Umbra::Vector3
struct Umbra_Vector3 {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const Umbra_Vector3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Umbra_Vector3Array::Add(const Umbra_Vector3& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Umbra_Vector3));
    if (index != (uint32_t)-1) {
        new (&static_cast<Umbra_Vector3*>(data)[index]) Umbra_Vector3(item);
    }
    return index;
}
}   // namespace f4m_1427b4d90

// @f4 0x1427b4e00
// BSTObjectArena<BSPreCulledObjects::ObjectRecord,BSTObjectArenaScrapAlloc,512>::Add   bstobjectarena.h:176
namespace f4m_1427b4e10 {
struct Pair_1427b4e10
{
    uint64_t first;
    uint64_t second;
};

struct Container_1427b4e10
{
    char pad00[0x38];
    uint32_t count;         // 0x38

    uint32_t BSTObjectArena_Add(const Pair_1427b4e10* value);
};

Pair_1427b4e10* BSTObjectArena_Reserve(Container_1427b4e10* self);

uint32_t Container_1427b4e10::BSTObjectArena_Add(const Pair_1427b4e10* value)
{
    Pair_1427b4e10* slot = BSTObjectArena_Reserve(this);
    if (slot)
    {
        slot->first = value->first;
        slot->second = value->second;
    }
    return count - 1;
}
}   // namespace f4m_1427b4e10

// @f4 0x1427b4e50
// BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427b4e60 {
struct Umbra_Tome;  // Umbra::Tome
class ScrapHeap;

// BSTArray<Umbra::Tome*, BSScrapArrayAllocator>
struct Umbra_TomePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Umbra_TomePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Umbra_Tome*));
}
}   // namespace f4m_1427b4e60

// @f4 0x1427b4e90
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427b4ea0 {
struct BSPrecomputedVisibility_CellVisibilityDataRecord;  // BSPrecomputedVisibility::CellVisibilityDataRecord

// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>
struct BSPrecomputedVisibility_CellVisibilityDataRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPrecomputedVisibility_CellVisibilityDataRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord) */);
}
}   // namespace f4m_1427b4ea0

// @f4 0x1427b4ed0
// BSTArray<BSPreCulledObjects::ObjectRecord,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427b4ee0 {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPreCulledObjects_ObjectRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPreCulledObjects::ObjectRecord) */);
}
}   // namespace f4m_1427b4ee0

// @f4 0x1427b4f10
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427b4f20 {
struct BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdate;  // BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate

// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate, BSTArrayHeapAllocator>
struct BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdateArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPrecomputedVisibility_MultiCellVisibilityData_PendingDynamicObjectUpdateArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate) */);
}
}   // namespace f4m_1427b4f20

// @f4 0x1427b4f50
// BSTArray<Umbra::Vector3,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427b4f60 {
struct Umbra_Vector3;  // Umbra::Vector3
class ScrapHeap;

// BSTArray<Umbra::Vector3, BSScrapArrayAllocator>
struct Umbra_Vector3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Umbra_Vector3ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(Umbra::Vector3) */);
}
}   // namespace f4m_1427b4f60

// @f4 0x1427b4f90
// BSTArray<Umbra::Vector3,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1427b4fa0 {
struct Umbra_Vector3;  // Umbra::Vector3

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Umbra_Vector3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(Umbra::Vector3) */);
}
}   // namespace f4m_1427b4fa0

// @f4 0x1427b4fd0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1427b4fe0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1427b4fe0

// @f4 0x1427b5060
// BSTArray<Umbra::Tome const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1427b5070 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1427b5070

// @f4 0x1427b50d0
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1427b50e0 {
struct RefBase_1427b50e0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1427b50e0 {
    RefBase_1427b50e0* obj;
};
struct Elem16_1427b50e0 {
    RefBase_1427b50e0* obj;
    uint64_t unk08;
};

struct ScrapArr_1427b50e0 {
    Elem16_1427b50e0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_3(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1427b50e0::BSTArray_Clear_3(bool freeMem) {
    Elem16_1427b50e0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1427b50e0

// @f4 0x1427b5150
// BSTArray<Umbra::Vector3,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1427b5160 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1427b5160

// @f4 0x1427b5380
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_1427b5390 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1427b5390

// @f4 0x1427b54c0
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1427b54d0 {
// BSTArray<BSPrecomputedVisibility::MultiCellVisibilityData::PendingDynamicObjectUpdate,
// BSTArrayHeapAllocator>::DestructItems  // src: PDB 1.10.155
// Releases the intrusive reference held by each pending dynamic-object update.

// Object referenced by a pending update: vtable, intrusive reference count, then payload.  // src: PDB 1.10.155
struct PendingObject  // src: PDB 1.10.155
{
    virtual void firstVirtual();
    virtual void ReleaseRef();
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

void BSTArray_DestructItems_2(BSTArrayHeapAllocator* pArray, unsigned int aiStartIndex, unsigned int aiCount)
{
    // One pending update is 16 bytes: an intrusive object pointer and a removal flag.  // src: PDB 1.10.155
    PendingObject** pUpdate = reinterpret_cast<PendingObject**>((char*)pArray->data + (size_t)aiStartIndex * 16);
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            PendingObject* pObject = *pUpdate;
            if (pObject != nullptr && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
                pObject->ReleaseRef();
            pUpdate += 2;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1427b54d0

// @f4 0x1427b55b0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1133
namespace f4m_1427b55c0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _1427b55c0_Entry {
    uint64_t val;
    _1427b55c0_Entry* next;
};

struct _1427b55c0_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _1427b55c0_Entry* sentinel;
    uint64_t f18;
    _1427b55c0_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_1427b55c0(const uint64_t* key, uint64_t* out);
};

bool _1427b55c0_Table::Find_1427b55c0(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    BSCRC32_GenerateCRC(&h, *key, 0);
    _1427b55c0_Entry* found = 0;
    if (entries) {
        _1427b55c0_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_1427b55c0

// @f4 0x1427b5640
// BSTSetBase<BSTSetTraits<NiAVObject *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_1427b5650 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_1427b5650 { uint64_t key; ScatterEntry_1427b5650* next; };

struct ScatterTable_1427b5650 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1427b5650* sentinel;
    uint8_t pad18[8];
    ScatterEntry_1427b5650* entries;

    __forceinline ScatterEntry_1427b5650* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_1427b5650* result = 0;
        if (entries) {
            ScatterEntry_1427b5650* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1427b5650 {
    uint8_t pad0[0x8];
    ScatterTable_1427b5650 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_1427b5650(Owner_1427b5650* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_1427b5650

// @f4 0x1427b56e0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:236
namespace f4m_1427b56f0 {
struct HashEntry_1427b56f0
{
    uint64_t value;     // 00
    HashEntry_1427b56f0* next;    // 08
};

struct HashTable_1427b56f0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1427b56f0* BSTScatterTableKernel_GetNewEntry(HashTable_1427b56f0* table, HashEntry_1427b56f0* entries)
{
    HashEntry_1427b56f0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1427b56f0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1427b56f0

// @f4 0x1427b5740
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:171
namespace f4m_1427b5750 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1427b5750 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1427b5750(const Entry_1427b5750* a_it, const Entry_1427b5750* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1427b5750* BSTScatterTableKernel_GetOccupied(Entry_1427b5750* a_begin, Entry_1427b5750* a_end)
{
    while (IsEmpty_1427b5750(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1427b5750

// @f4 0x1427b5770
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:217
namespace f4m_1427b5780 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1427b5780

// @f4 0x1427b5790
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:215
namespace f4m_1427b57a0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1427b57a0

// @f4 0x1427b57b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:213
namespace f4m_1427b57c0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1427b57c0

// @f4 0x1427b57c0
// BSTSingletonSDM<BSPrecomputedVisibility::MultiCellVisibilityData,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1427b57d0 {
extern unsigned char DAT_14671ec50[];
extern void* DAT_1458d0aa8;
void* BSPrecomputedVisibility_MultiCellVisibilityData_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1458d0aa8 == 0)
    {
        DAT_1458d0aa8 = BSPrecomputedVisibility_MultiCellVisibilityData_ctor(DAT_14671ec50);
    }
}
}   // namespace f4m_1427b57d0

// @f4 0x1427b57f0
// BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData,BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData> > >::InitSDM   bstsingleton.h:101
namespace f4m_1427b5800 {
extern unsigned char DAT_14671ec50[];
extern void* DAT_1458d0aa8;
void* BSPrecomputedVisibility_MultiCellVisibilityData_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1458d0aa8 == 0)
    {
        DAT_1458d0aa8 = BSPrecomputedVisibility_MultiCellVisibilityData_ctor(DAT_14671ec50);
    }
}
}   // namespace f4m_1427b5800

// @f4 0x1427b5820
// BSTArray<Umbra::Vector3,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1427b5830 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 12-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1427b5830 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1427b5830::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 12);
}
}   // namespace f4m_1427b5830

// @f4 0x1427b5880
// BSTSingletonSDM<BSPrecomputedVisibility::MultiCellVisibilityData,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1427b5890 {
extern void* DAT_1458d0aa8;
void BSPrecomputedVisibility_MultiCellVisibilityData_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_1458d0aa8 != 0)
    {
        BSPrecomputedVisibility_MultiCellVisibilityData_dtor(DAT_1458d0aa8);
        DAT_1458d0aa8 = 0;
    }
}
}   // namespace f4m_1427b5890

// @f4 0x1427b58b0
// BSTSingletonSDMBase<BSTSDMTraits<BSPrecomputedVisibility::MultiCellVisibilityData,BSTSingletonSDMOpStaticBuffer<BSPrecomputedVisibility::MultiCellVisibilityData> > >::KillSDM   bstsingleton.h:128
namespace f4m_1427b58c0 {
extern void* DAT_1458d0aa8;
void BSPrecomputedVisibility_MultiCellVisibilityData_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_1458d0aa8 != 0)
    {
        BSPrecomputedVisibility_MultiCellVisibilityData_dtor(DAT_1458d0aa8);
        DAT_1458d0aa8 = 0;
    }
}
}   // namespace f4m_1427b58c0

// @f4 0x1427b58e0
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1427b58f0 {
struct BSPrecomputedVisibility_CellVisibilityDataRecord;  // BSPrecomputedVisibility::CellVisibilityDataRecord

// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>
struct BSPrecomputedVisibility_CellVisibilityDataRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPrecomputedVisibility_CellVisibilityDataRecordArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord) */);
}
}   // namespace f4m_1427b58f0

// @f4 0x1427b5910
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:148
namespace f4m_1427b5920 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1427b5920

// @f4 0x1427b5920
// BSTObjectArena<BSPreCulledObjects::ObjectRecord,BSTObjectArenaScrapAlloc,512>::PageEnd   bstobjectarena.h:66
namespace f4m_1427b5930 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd(Obj* self) { return (Obj*)((char*)self + 0x2000); }
}   // namespace f4m_1427b5930

// @f4 0x1427b5ca0
// BSTSmartPointerIntrusiveRefCount<BSPrecomputedVisibility::TomeCollection>::Release   bstsmartpointer.h:428
namespace f4m_1427b5cb0 {
class MemoryManager;

struct ReferencedResourceStorag1427b5cb0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSPrecomputedVisibility_TomeCollection_dtor(ReferencedResourceStorag1427b5cb0* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1427b5cb0(ReferencedResourceStorag1427b5cb0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSPrecomputedVisibility_TomeCollection_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1427b5cb0

// @f4 0x1427b5da0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:691
namespace f4m_1427b5db0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1427b5db0

// @f4 0x1427b5dc0
// BSTSetBase<BSTSetTraits<NiAVObject *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_1427b5dd0 {
struct UnkTable_1427b5dd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1427b5dd0
{
    uint64_t unk00;
    UnkTable_1427b5dd0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1427b5dd0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement(UnkOwner_1427b5dd0* owner, uint64_t* key)
{
    UnkTable_1427b5dd0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1427b5dd0

// @f4 0x1427b5e10
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1159
namespace f4m_1427b5e20 {
// The owning hash table; its entry block hangs off the object.  src: reasoned name
struct HashTableOwner {
    uint8_t unknown00[0x20];
    void* entries;   // 0x20
};

// The tag the removal helper takes but does not use.  src: reasoned name
struct RemoveTag {
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashTableOwner* owner, void* entries, uint32_t hash, const uint64_t* key, const RemoveTag& tag);

// Hashes the key and erases its entry.  src: reasoned name
void eraseEntry(HashTableOwner* owner, const uint64_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    RemoveTag tag;
    BSTScatterTableKernel_ConditionalRemoveAt(owner, owner->entries, hash, key, tag);
}
}   // namespace f4m_1427b5e20

// @f4 0x1427b5e60
// BSTObjectArena<BSPreCulledObjects::ObjectRecord,BSTObjectArenaScrapAlloc,512>::Reserve   bstobjectarena.h:72
namespace f4m_1427b5e70 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x2000];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x2000) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x2008);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_1427b5e70

// @f4 0x1427b5ef0
// BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1427b5f00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1427b5f00

// @f4 0x1427b5f30
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *   bstscattertable.h:370
namespace f4m_1427b5f40 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1427b5f40

// @f4 0x1427b60d0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiAVObject *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,N   bstscattertable.h:1077
namespace f4m_1427b60e0 {
struct HashMap_1427b60e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1427b60e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1427b60e0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1427b60e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1427b60e0

// @f4 0x1427b64c0
// Umbra::OcclusionBuffer::isAABBVisible   umbraquery.hpp:576
namespace f4m_1427b64d0 {
int32_t Umbra_OcclusionBuffer_testAABBVisibility(void* a, void* b, void* c, void* d, void* e);

// True when Umbra_OcclusionBuffer_testAABBVisibility with two null trailing arguments returns non-zero.
bool Umbra_OcclusionBuffer_isAABBVisible(void* a, void* b, void* c)
{
    return Umbra_OcclusionBuffer_testAABBVisibility(a, b, c, 0, 0) != 0;
}
}   // namespace f4m_1427b64d0
