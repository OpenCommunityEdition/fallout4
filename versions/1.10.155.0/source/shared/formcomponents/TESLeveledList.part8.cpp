#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <atomic>
#include <math.h>
#include <new>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14015df20
// BSCRC32::CRC<TESLeveledList const *>   bscrc32.h:107
namespace f4m_14015df30 {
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
}   // namespace f4m_14015df30

// @f4 0x14015df40
// BSCRC32::CRC<TESLeveledList const *>   bscrc32.h:96
namespace f4m_14015df50 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_14015df50

// @f4 0x14015e040
// BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:606
namespace f4m_14015e050 {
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
bool ScatterTable64_Remove_14015e050(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_14015e050

// @f4 0x14015e580
// BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:342
namespace f4m_14015e590 {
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
}   // namespace f4m_14015e590

// @f4 0x14015e6b0
// BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14015e6c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14015e6c0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14015ee50
// BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1024
namespace f4m_14015ee60 {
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
}   // namespace f4m_14015ee60

// @f4 0x14015eff0
// BSTScatterTableEntry<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14015f000 {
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

// BSTScatterTableEntry<TESLeveledList*, TESGlobal*>: one slot of the hash table.
struct TESLeveledListTESGlobalEntry {
    void* key;
    void* value;
    TESLeveledListTESGlobalEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESLeveledListTESGlobalEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESLeveledListTESGlobalEntry* TESLeveledListTESGlobalEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14015f000

// @f4 0x14015f270
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14015f280 {
struct CALCED_OBJECT;  // CALCED_OBJECT
class ScrapHeap;

// BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>
struct CALCED_OBJECTArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CALCED_OBJECTArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(CALCED_OBJECT) */);
}
}   // namespace f4m_14015f280

// @f4 0x14015f2b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14015f2c0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<TESLeveledList*, TESGlobal*>: one slot of the hash table.
struct TESLeveledListTESGlobalEntry {
    void* key;
    void* value;
    TESLeveledListTESGlobalEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList*, TESGlobal*>>
struct TESLeveledListTESGlobalEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESLeveledListTESGlobalEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESLeveledListTESGlobalEntry), 0, false);
}
}   // namespace f4m_14015f2c0

// @f4 0x14015f360
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14015f370 {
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
}   // namespace f4m_14015f370

// @f4 0x14015f3d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:301
namespace f4m_14015f3e0 {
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
}   // namespace f4m_14015f3e0

// @f4 0x14015f430
// BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1133
namespace f4m_14015f440 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14015f440
{
    uint64_t key;
    uint64_t value;
    HashEntry_14015f440* next;
};

struct HashMap_14015f440
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14015f440* sentinel;
    uint64_t unk18;
    HashEntry_14015f440* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_14015f440* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14015f440* found = nullptr;
    if (map->entries) {
        HashEntry_14015f440* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14015f440

// @f4 0x14015f4e0
// TESLeveledList::GetMaxLevelDifference   tesleveledlist.h:204
namespace f4m_14015f4f0 {
int TESLeveledList_GetMaxLevelDifference()
{
    return 0;
}
}   // namespace f4m_14015f4f0

// @f4 0x14015f4f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:236
namespace f4m_14015f500 {
// BSTScatterTableEntry<TESLeveledList*, TESGlobal*>: one slot of the hash table.
struct TESLeveledListTESGlobalEntry {
    void* key;
    void* value;
    TESLeveledListTESGlobalEntry* next;
};

// BSTScatterTableKernel for keys TESLeveledList* and values TESGlobal*: the counts of a hash table.
struct TESLeveledListTESGlobalEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESLeveledListTESGlobalEntry* BSTScatterTableKernel_GetNewEntry(TESLeveledListTESGlobalEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESLeveledListTESGlobalEntry* TESLeveledListTESGlobalEntryKernel::BSTScatterTableKernel_GetNewEntry(TESLeveledListTESGlobalEntry* entries)
{
    TESLeveledListTESGlobalEntry* entry = nullptr;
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
}   // namespace f4m_14015f500

// @f4 0x14015f550
// TESLeveledList::GetOverrideName   tesleveledlist.h:205
namespace f4m_14015f560 {
// TESLeveledList virtual slot 10 (src: RTTI): a stub that always reports zero.
int TESLeveledList_GetOverrideName()
{
    return 0;
}
}   // namespace f4m_14015f560

// @f4 0x14015f560
// BSTScatterTableDefaultHashPolicy<TESLeveledList const *>::Hash   bstscattertable.h:1634
namespace f4m_14015f570 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14015f570

// @f4 0x14015f630
// BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:148
namespace f4m_14015f640 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14015f640

// @f4 0x14015f670
// BSTScatterTableDefaultKVStorage<TESLeveledList const *,TESGlobal *>::QKey   bstscattertable.h:1615
namespace f4m_14015f680 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_14015f680

// @f4 0x14015f680
// BSTScatterTableEntry<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14015f690 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14015f690

// @f4 0x14015f690
// TESLeveledList::QKeywordChanceData   tesleveledlist.h:200
namespace f4m_14015f6a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* TESLeveledList_QKeywordChanceData(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14015f6a0

// @f4 0x14015f6a0
// TESLeveledList::QLeveledListSize   tesleveledlist.h:193
namespace f4m_14015f6b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t unk29;
};

unsigned int TESLeveledList_QLeveledListSize(UnkObject* self) {
    return self->unk29;
}
}   // namespace f4m_14015f6b0

// @f4 0x14015f6b0
// TESLeveledList::QMaxListIndex   tesleveledlist.h:197
namespace f4m_14015f6c0 {
// Largest value this record's byte-sized field can hold.
uint32_t TESLeveledList_QMaxListIndex()
{
    return 0xff;
}
}   // namespace f4m_14015f6c0

// @f4 0x14015f6c0
// TESLeveledList::QScriptAddedListSize   tesleveledlist.h:195
namespace f4m_14015f6d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int TESLeveledList_QScriptAddedListSize(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_14015f6d0

// @f4 0x14015f6d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:163
namespace f4m_14015f6e0 {
// src: reasoned name

extern unsigned char DAT_1436d7a48[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436d7a48;
}
}   // namespace f4m_14015f6e0

// @f4 0x14015f6e0
// BSTScatterTableDefaultKVStorage<TESLeveledList const *,TESGlobal *>::QValue   bstscattertable.h:1616
namespace f4m_14015f6f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14015f6f0

// @f4 0x14015f6f0
// BSTScatterTableEntry<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14015f700 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14015f700

// @f4 0x14015f700
// BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:916
namespace f4m_14015f710 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct RecordChunkMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, RecordChunkMapTag> RecordChunkScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    RecordChunkScatterTable* table,
    RecordChunkScatterTable::Entry* entries,
    uint32_t hash,
    RecordChunkScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, RecordChunkMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, RecordChunkMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14015f710

// @f4 0x14015f810
// BSTHashMapBase<BSTHashMapTraits<TESLeveledList const *,TESGlobal *,BSTDefaultScatterTable<TESLeveledList const *,TESGlobal *> > >::Remove   bsthashmap.h:238
namespace f4m_14015f820 {
struct UnkTable_14015f820
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14015f820
{
    uint64_t unk00;
    UnkTable_14015f820 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_14015f820* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14015f820* owner, uint64_t* key)
{
    UnkTable_14015f820* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14015f820

// @f4 0x14015f860
// BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:691
namespace f4m_14015f870 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_14015f870

// @f4 0x14015f880
// BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1159
namespace f4m_14015f890 {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, bool* removed);

bool BSTScatterTableBase_RemoveImpl(HashTable* table, const uint64_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_14015f890

// @f4 0x14015f8d0
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::RemoveLast   bstarray.inl:1173
namespace f4m_14015f8e0 {
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    ~BSScrapArray() throw()
    {
        if (data)
        {
            Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSTArrayBase base;      // 0x18
};

class ContainerItemExtra
{
public:
    ~ContainerItemExtra() throw();
    char pad[0x20];
};

struct CALCED_ENTRY { char pad[8]; };

struct CALCED_OBJECT
{
    ~CALCED_OBJECT() throw() {}
    char pad00[0x18];
    ContainerItemExtra extra;               // 0x18
    BSScrapArray<CALCED_ENTRY> entries;     // 0x38
};

template <class T, class A>
class BSTArray : public A
{
public:
    void RemoveLast();

    BSTArrayBase base;      // 0x18
};

// src: PC_PDB_2019 0x14015f8e0
template <>
void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::RemoveLast()
{
    CALCED_OBJECT* last = (CALCED_OBJECT*)data + (base.size - 1);
    last->~CALCED_OBJECT();
    --base.size;
}
}   // namespace f4m_14015f8e0

// @f4 0x14015f980
// BSTScatterTableKernel<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:370
namespace f4m_14015f990 {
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
}   // namespace f4m_14015f990

// @f4 0x14015fad0
// BSTScatterTableBase<BSTScatterTableTraits<TESLeveledList const *,TESGlobal *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESLeveledList const *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1077
namespace f4m_14015fae0 {
struct HashMap_14015fae0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14015fae0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14015fae0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14015fae0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14015fae0
