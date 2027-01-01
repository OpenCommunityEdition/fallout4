#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"
#include <intrin.h>

// @f4 0x142418d70
// BSTranslator::AddTranslation   bstranslator.cpp:25
namespace f4m_142418d80 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl(void*);

void BSTranslator_AddTranslation(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl(&apArg1->m8);
}
}   // namespace f4m_142418d80

// @f4 0x142418d80
// BSTranslator::GetTranslation   bstranslator.cpp:17
namespace f4m_142418d90 {
struct Inner142418d90;

struct Outer142418d90 {
    void* unk00;
    uint8_t inner[0x8];
};

void BSTScatterTableBase_GetAtImpl(void* inner, void* second, void* first);

// Forwards to the inner object with the two arguments in its order.
void BSTranslator_GetTranslation(Outer142418d90* outer, void* first, void* second)
{
    BSTScatterTableBase_GetAtImpl(outer->inner, second, first);
}
}   // namespace f4m_142418d90

// @f4 0x142418da0
// BSCRC32::CRC<BSFixedStringWCS>   bscrc32.h:107
namespace f4m_142418db0 {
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
}   // namespace f4m_142418db0

// @f4 0x142418dc0
// BSCRC32::CRC<BSFixedStringWCS>   bscrc32.h:96
namespace f4m_142418dd0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_142418dd0

// @f4 0x142418de0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:342
namespace f4m_142418df0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSFixedStringWCS_op_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSFixedStringWCS_op_assign(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_142418df0

// @f4 0x142418e50
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:438
namespace f4m_142418e60 {
struct FixedStrW_142418e60 { const void* pData; };
extern "C" {
void BSFixedStringWCS_ctor(FixedStrW_142418e60* dst, const FixedStrW_142418e60* src);
void BSFixedStringWCS_op_assign(FixedStrW_142418e60* dst, const FixedStrW_142418e60* src);
}
struct ScatterEntry_142418e60;
struct ScatterTable_142418e60;

extern "C" {
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_142418e60* dst, ScatterEntry_142418e60* next, const FixedStrW_142418e60* key, const FixedStrW_142418e60* value);
}
extern ScatterEntry_142418e60* BSTScatterTableKernel_GetNewEntry(ScatterTable_142418e60* table, ScatterEntry_142418e60* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_142418e60 {
    FixedStrW_142418e60 key;
    FixedStrW_142418e60 value;
    ScatterEntry_142418e60* next;

    __forceinline ScatterEntry_142418e60(ScatterEntry_142418e60* nextEntry, const FixedStrW_142418e60& newKey, const FixedStrW_142418e60& newValue) {
        BSFixedStringWCS_ctor(&key, &newKey); BSFixedStringWCS_ctor(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable_142418e60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142418e60* sentinel;

    bool SetAt(ScatterEntry_142418e60* entries, uint32_t hash, const FixedStrW_142418e60* key, const FixedStrW_142418e60* value);
};

// src: PC_PDB_2019 0x142418e60
bool ScatterTable_142418e60::SetAt(ScatterEntry_142418e60* entries, uint32_t hash, const FixedStrW_142418e60* key, const FixedStrW_142418e60* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142418e60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142418e60(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142418e60* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSFixedStringWCS_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142418e60* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142418e60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142418e60), entry, sizeof(ScatterEntry_142418e60));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142418e60

// @f4 0x142418fc0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1058
namespace f4m_142418fd0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_142418fd0

// @f4 0x142419050
// BSTScatterTableDefaultKVStorage<BSFixedStringWCS,BSFixedStringWCS>::BSTScatterTableDefaultKVStorage<BSFixedStringWCS,BSFixedStringWCS>   bstscattertable.h:1611
namespace f4m_142419060 {
void BSFixedStringWCS_ctor(NiObject* object1, NiObject* object2);

NiObject* BSTScatterTableDefaultKVStorage_ctor(NiObject* object1, NiObject* object2, NiObject* object3)
{
    BSFixedStringWCS_ctor(object1, object2);
    BSFixedStringWCS_ctor(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8), object3);
    return object1;
}
}   // namespace f4m_142419060

// @f4 0x142419080
// BSTScatterTableEntry<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_142419090 {
uint64_t BSFixedStringWCS_ctor(uint64_t, uint64_t);

uint64_t BSTScatterTableEntry_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    BSFixedStringWCS_ctor(arg1, arg3);
    BSFixedStringWCS_ctor(arg1 + 0x8, arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    return arg1;
}
}   // namespace f4m_142419090

// @f4 0x1424190f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_142419100 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct ListNode
{
    ListNode* next;
    ListNode* previous;
    void* value;
};

struct ListAllocator
{
    ListNode* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

ListNode* ListAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return static_cast<ListNode*>(MemoryManager_Allocate(&DAT_1438cc980, count * sizeof(ListNode), 0, false));
}
}   // namespace f4m_142419100

// @f4 0x142419140
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:209
namespace f4m_142419150 {
uint64_t BSFixedStringWCS_ctor(uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        BSFixedStringWCS_ctor(arg1, arg3);
        BSFixedStringWCS_ctor(arg1 + 0x8, arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    }
}
}   // namespace f4m_142419150

// @f4 0x1424191a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:301
namespace f4m_1424191b0 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const Entry* chainEnd;

    Entry* FindBucket(Entry* entries, uint32_t hash) const
    {
        if (!entries)
        {
            return 0;
        }
        const size_t mask = capacity - 1;
        return entries + (mask & hash);
    }
};

Entry* BSTScatterTableKernel_GetAt_2(const EntryTable* table, Entry* entries,
    uint32_t hash, const void* const* key)
{
    Entry* result = 0;
    Entry* entry = table->FindBucket(entries, hash);
    if (entry && entry->next)
    {
        do
        {
            if (entry->key == *key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        }
        while (entry && entry != table->chainEnd);
    }
    return result;
}
}   // namespace f4m_1424191b0

// @f4 0x142419200
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1133
namespace f4m_142419210 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedStringWCS_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSFixedStringWCS_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_142419210

// @f4 0x1424192a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:236
namespace f4m_1424192b0 {
// BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS>: one slot of the hash table.
struct BSFixedStringWCSBSFixedStringWCSEntry {
    void* key;
    void* value;
    BSFixedStringWCSBSFixedStringWCSEntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringWCS and values BSFixedStringWCS: the counts of a hash table.
struct BSFixedStringWCSBSFixedStringWCSEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringWCSBSFixedStringWCSEntry* GetNewEntry(BSFixedStringWCSBSFixedStringWCSEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringWCSBSFixedStringWCSEntry* BSFixedStringWCSBSFixedStringWCSEntryKernel::GetNewEntry(BSFixedStringWCSBSFixedStringWCSEntry* entries)
{
    BSFixedStringWCSBSFixedStringWCSEntry* entry = nullptr;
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
}   // namespace f4m_1424192b0

// @f4 0x142419300
// BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>::Hash   bstscattertable.h:1634
namespace f4m_142419310 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_142419310

// @f4 0x142419390
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:916
namespace f4m_1424193a0 {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1424193a0

// @f4 0x1424194b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:370
namespace f4m_1424194c0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1424194c0

// @f4 0x142419600
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS,BSFixedStringWCS,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1077
namespace f4m_142419610 {
struct HashMap_142419610
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_142419610* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_142419610* map);

void BSTScatterTableBase_SetAtImpl(HashMap_142419610* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_142419610
