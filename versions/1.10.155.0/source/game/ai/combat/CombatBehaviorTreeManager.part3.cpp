#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include <string.h>
#include <stddef.h>
#include <atomic>
#include <intrin.h>

// @f4 0x1410ca840
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:342
namespace f4m_1410ca850 {
// Chained hash node: key, mapped value and the link to the next node in the bucket.
struct HashChainNode {
    uint64_t key;
    uint64_t value;
    HashChainNode* next;
};

// Map header: bucket count (a power of two) and the chain terminator.
struct HashChainMap {
    uint32_t reserved0;
    uint32_t bucketCount;
    uint64_t reserved8;
    HashChainNode* end;
};

bool BSTScatterTableKernel_GetAt(HashChainMap* self, HashChainNode* buckets, uint32_t hash, uint64_t* keyPtr, uint64_t* valuePtr)
{
    HashChainNode* found = nullptr;
    if (buckets != nullptr) {
        HashChainNode* node = &buckets[(self->bucketCount - 1) & hash];
        if (node != nullptr && node->next != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != nullptr && node != self->end);
        }
    }

    bool ok = found != nullptr;
    if (ok) {
        *valuePtr = found->value;
    }
    return ok;
}
}   // namespace f4m_1410ca850

// @f4 0x1410ca8e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:438
namespace f4m_1410ca8f0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1410ca8f0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1410ca8f0* m_next;     // 10

	ScatterEntry_1410ca8f0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1410ca8f0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1410ca8f0* a_entry, ScatterEntry_1410ca8f0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1410ca8f0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1410ca8f0* m_eolPtr;   // 10

	ScatterEntry_1410ca8f0* BSTScatterTableKernel_GetNewEntry(ScatterEntry_1410ca8f0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1410ca8f0* Find(ScatterEntry_1410ca8f0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1410ca8f0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_1410ca8f0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1410ca8f0::BSTScatterTableKernel_SetAt(ScatterEntry_1410ca8f0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1410ca8f0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1410ca8f0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1410ca8f0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1410ca8f0* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1410ca8f0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1410ca8f0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1410ca8f0), entry, sizeof(ScatterEntry_1410ca8f0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1410ca8f0

// @f4 0x1410caa50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1058
namespace f4m_1410caa60 {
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
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1410caa60

// @f4 0x1410caae0
// BSTScatterTableDefaultKVStorage<BSFixedString,CombatBehaviorTree *>::BSTScatterTableDefaultKVStorage<BSFixedString,CombatBehaviorTree *>   bstscattertable.h:1611
namespace f4m_1410caaf0 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1410caaf0

// @f4 0x1410cab10
// BSTScatterTableEntry<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1410cab20 {
extern "C" {
void BSFixedString_ctor(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1410cab20

// @f4 0x1410cae10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1410cae20 {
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

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1410cae20

// @f4 0x1410caf60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:209
namespace f4m_1410caf70 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1410caf70

// @f4 0x1410cb110
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:301
namespace f4m_1410cb120 {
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
}   // namespace f4m_1410cb120

// @f4 0x1410cb170
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1133
namespace f4m_1410cb180 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1410cb180
{
    uint64_t key;
    uint64_t value;
    HashEntry_1410cb180* next;
};

struct HashMap_1410cb180
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1410cb180* sentinel;
    uint64_t unk18;
    HashEntry_1410cb180* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_1410cb180* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1410cb180* found = nullptr;
    if (map->entries) {
        HashEntry_1410cb180* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1410cb180

// @f4 0x1410cb270
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:236
namespace f4m_1410cb280 {
// BSTScatterTableEntry: pNext at 0x10, 24 bytes total // src: PDB 1.10.155
struct ScatterEntry
{
    void* key;             // 0x00
    void* value;           // 0x08
    ScatterEntry* pNext;   // 0x10
};

// BSTScatterTableKernel: gap0@0 (1 byte), uiSize@4, uiFree@8, uiLastFree@C, pTerminator@10 // src: PDB 1.10.155
struct ScatterKernel
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterEntry* apTable);
};

// BSTScatterTableKernel<...>::GetNewEntry  // src: PDB 1.10.155
ScatterEntry* ScatterKernel::BSTScatterTableKernel_GetNewEntry(ScatterEntry* apTable)
{
    unsigned int freeCount = uiFree;
    ScatterEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & mask;
            if (apTable[uiLastFree].pNext == nullptr)
                result = &apTable[uiLastFree];
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1410cb280

// @f4 0x1410cb470
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:916
namespace f4m_1410cb480 {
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
}   // namespace f4m_1410cb480

// @f4 0x1410cb5a0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,CombatBehaviorTree *,BSTDefaultScatterTable<BSFixedString,CombatBehaviorTree *> > >::SetAt   bsthashmap.h:182
namespace f4m_1410cb5b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_2(void*);

void BSTHashMapBase_SetAt(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_1410cb5b0

// @f4 0x1410cb5b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:370
namespace f4m_1410cb5c0 {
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
}   // namespace f4m_1410cb5c0

// @f4 0x1410cb700
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1077
namespace f4m_1410cb710 {
struct HashMap_1410cb710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1410cb710* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1410cb710* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1410cb710* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1410cb710

// @f4 0x142abc270
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abc280 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abc280

// @f4 0x142abc290
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abc2a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abc2a0
