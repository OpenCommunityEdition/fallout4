#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "BSTArray.h"
#include <stdlib.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include <cstdint>
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14014a770
// BSCRC32::CRC<TESLevCharacter *>   bscrc32.h:107
namespace f4m_14014a780 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14014a780

// @f4 0x14014a790
// BSCRC32::CRC<TESLevCharacter *>   bscrc32.h:96
namespace f4m_14014a7a0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_14014a7a0

// @f4 0x14014abb0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:342
namespace f4m_14014abc0 {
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
}   // namespace f4m_14014abc0

// @f4 0x14014ad90
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:962
namespace f4m_14014ada0 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_14014ada0

// @f4 0x14014b0a0
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14014b0b0 {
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
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 88);
    return storage;
}
}   // namespace f4m_14014b0b0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14014b130
// BSTDefaultScrapScatterTable<TESLevCharacter *,TESForm *>::BSTDefaultScrapScatterTable<TESLevCharacter *,TESForm *>   bstscraphashmap.h:63
namespace f4m_14014b140 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScrapScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14014b140

// @f4 0x14014b150
// BSTHashMapBase<BSTHashMapTraits<TESLevCharacter *,TESForm *,BSTDefaultScrapScatterTable<TESLevCharacter *,TESForm *> > >::BSTHashMapBase<BSTHashMapTraits<TESLevCharacter *,TESForm *,BSTDefaultScrapSca   bsthashmap.h:153
namespace f4m_14014b160 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_14014b160

// @f4 0x14014b170
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:1012
namespace f4m_14014b180 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1436d64f4;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_14014b180 {
    uint64_t payload[2];
    ScrapEntry_14014b180* next;
};

struct ScrapStorage_14014b180 {
    ScrapHeap* heap;
    ScrapEntry_14014b180* entries;

    ScrapStorage_14014b180() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_14014b180 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_14014b180 storage;

    void ClearEntries() {
        ScrapEntry_14014b180* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_14014b180(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_14014b180(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_14014b180::ScrapTable_14014b180(uint32_t initialSize)
    : capacity(CalcPow2Cap_14014b180(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1436d64f4),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_14014b180*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_14014b180), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_14014b180

// @f4 0x14014b300
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTSca   bstscraphashmap.h:32
namespace f4m_14014b310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_14014b310

// @f4 0x14014b340
// BSTScrapHashMap<TESLevCharacter *,TESForm *>::BSTScrapHashMap<TESLevCharacter *,TESForm *>   bstscraphashmap.h:83
namespace f4m_14014b350 {
void BSTScatterTableBase_ctor(void*);

void* BSTScrapHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_14014b350

// @f4 0x14014b4e0
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:1024
namespace f4m_14014b4f0 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_14014b4f0

// @f4 0x14014b750
// BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14014b760 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESLevCharacter*, TESForm*>: one slot of the hash table.
struct TESLevCharacterTESFormEntry {
    void* key;
    void* value;
    TESLevCharacterTESFormEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESLevCharacterTESFormEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESLevCharacterTESFormEntry* TESLevCharacterTESFormEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14014b760

// @f4 0x14014ba90
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscraphashmap.h:38
namespace f4m_14014baa0 {
extern "C" {
    void ScrapHeap_Allocate(void* rcx, uint64_t rdx, uint32_t r8);
}

struct TargetObject {
    void* ptr;
};

void BSTScatterTableScrapAllocator_Allocate(TargetObject* rcx, uint32_t edx) {
    void* rcx_val = rcx->ptr;
    uint64_t rdx = (uint64_t)edx;
    rdx = (rdx + rdx * 2) << 3;
    uint32_t r8 = 0x10;

    ScrapHeap_Allocate(rcx_val, rdx, r8);
}
}   // namespace f4m_14014baa0

// @f4 0x14014bba0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:209
namespace f4m_14014bbb0 {
void BSTScatterTableKernel_ConstructEntry(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14014bbb0

// @f4 0x14014bbe0
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscraphashmap.h:43
namespace f4m_14014bbf0 {
void ScrapHeap_Deallocate(void*);

void BSTScatterTableScrapAllocator_Deallocate(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace f4m_14014bbf0

// @f4 0x14014bca0
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14014bcb0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    unsigned capacity;
};

extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

class TESBoundObject;
class TESForm;
class TESGlobal;
class BGSKeyword;
class ContainerItemExtra;
extern void ContainerItemExtra_dtor(ContainerItemExtra*) throw();

class ContainerItemExtra {
public:
    ~ContainerItemExtra() { ContainerItemExtra_dtor(this); }
    TESForm* ownerForm;
    union {
        TESGlobal* ownerGlobal;
        int ownerRank;
    } conditional;
    float healthMult;
};

template<class T, class U> struct BSTTuple {
    T first;
    U second;
};

struct INSTANCE_FILTER {
    unsigned levelOverride;
    unsigned char tierStartLevel;
    unsigned char altLevelsPerTier;
    bool epic;
    BSTArray<BSTTuple<BGSKeyword*, unsigned>, BSScrapArrayAllocator> keywordChances;
};

struct CALCED_OBJECT {
    TESBoundObject* object;
    const char* overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};

template<>
// src: PC_PDB_2019 0x14014bcb0
void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    CALCED_OBJECT* next = static_cast<CALCED_OBJECT*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~CALCED_OBJECT();
}
}   // namespace f4m_14014bcb0

// @f4 0x14014bd20
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:301
namespace f4m_14014bd30 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14014bd30

// @f4 0x14014be00
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:1133
namespace f4m_14014be10 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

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
    BSCRC32_GenerateCRC(&hash, *key, 0);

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
}   // namespace f4m_14014be10

// @f4 0x14014bf20
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:236
namespace f4m_14014bf30 {
// BSTScatterTableEntry<TESLevCharacter*, TESForm*>: one slot of the hash table.
struct TESLevCharacterTESFormEntry {
    void* key;
    void* value;
    TESLevCharacterTESFormEntry* next;
};

// BSTScatterTableKernel for keys TESLevCharacter* and values TESForm*: the counts of a hash table.
struct TESLevCharacterTESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESLevCharacterTESFormEntry* BSTScatterTableKernel_GetNewEntry(TESLevCharacterTESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESLevCharacterTESFormEntry* TESLevCharacterTESFormEntryKernel::BSTScatterTableKernel_GetNewEntry(TESLevCharacterTESFormEntry* entries)
{
    TESLevCharacterTESFormEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14014bf30

// @f4 0x14014bfb0
// BSTScatterTableDefaultHashPolicy<TESLevCharacter *>::Hash   bstscattertable.h:1634
namespace f4m_14014bfc0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14014bfc0

// @f4 0x14014c020
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14014c030 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 88);
}
}   // namespace f4m_14014c030

// @f4 0x14014c130
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:148
namespace f4m_14014c140 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14014c140

// @f4 0x14014c1b0
// BSTScatterTableDefaultKVStorage<TESLevCharacter *,TESForm *>::QKey   bstscattertable.h:1615
namespace f4m_14014c1c0 {
void* BSTScatterTableDefaultKVStorage_QKey(void* owner)
{
    return owner;
}
}   // namespace f4m_14014c1c0

// @f4 0x14014c1c0
// BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14014c1d0 {
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_14014c1d0

// @f4 0x14014c1d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:163
namespace f4m_14014c1e0 {
// src: reasoned name

extern unsigned char DAT_1436d64f4[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436d64f4;
}
}   // namespace f4m_14014c1e0

// @f4 0x14014c1e0
// BSTScatterTableDefaultKVStorage<TESLevCharacter *,TESForm *>::QValue   bstscattertable.h:1616
namespace f4m_14014c1f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14014c1f0

// @f4 0x14014c1f0
// BSTScatterTableEntry<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14014c200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14014c200

// @f4 0x14014c270
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:916
namespace f4m_14014c280 {
// Element of the hashed array (0x18 bytes).
struct Node14014c280 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls14014c280 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node14014c280* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_2(Cls14014c280*, Node14014c280*, int, Node14014c280*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls14014c280::BSTScatterTableBase_Rehash()
{
    uint32_t count = f04;
    Node14014c280* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node14014c280* data = (Node14014c280*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node14014c280), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node14014c280* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node14014c280* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_14014c280

// @f4 0x14014c4e0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:370
namespace f4m_14014c4f0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14014c4f0

// @f4 0x14014c700
// BSTScatterTableBase<BSTScatterTableTraits<TESLevCharacter *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLevCharacter *>,BSTScatterTableScrapAllocator<BSTScatterTableE   bstscattertable.h:1077
namespace f4m_14014c710 {
struct HashMap_14014c710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14014c710* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14014c710* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14014c710* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14014c710
