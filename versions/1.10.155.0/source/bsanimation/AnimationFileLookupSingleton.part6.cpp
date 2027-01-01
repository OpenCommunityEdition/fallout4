#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include <stdlib.h>
#include <string.h>
#include "MemoryManager.h"
#include <float.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416e9b40
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier   bstscattertable.h:438
namespace f4m_1416e9b50 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable::InsertEntry  // src: reasoned
    bool InsertEntry(
        ScatterTableEntry* entries,
        uint32_t hash,
        const uint64_t* key,
        const uint64_t* value);
};

bool BSTScatterTable::InsertEntry(
    ScatterTableEntry* entries,
    uint32_t hash,
    const uint64_t* key,
    const uint64_t* value) {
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
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterTableEntry), entry, sizeof(ScatterTableEntry));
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
}   // namespace f4m_1416e9b50

// @f4 0x1416e9cb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatt   bstscattertable.h:438
namespace f4m_1416e9cc0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1416e9cc0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1416e9cc0* m_next;     // 10

	ScatterEntry_1416e9cc0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1416e9cc0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1416e9cc0* a_entry, ScatterEntry_1416e9cc0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1416e9cc0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1416e9cc0* m_eolPtr;   // 10

	ScatterEntry_1416e9cc0* BSTScatterTableKernel_GetNewEntry_2(ScatterEntry_1416e9cc0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1416e9cc0* Find(ScatterEntry_1416e9cc0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1416e9cc0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_1416e9cc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1416e9cc0::BSTScatterTableKernel_SetAt(ScatterEntry_1416e9cc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1416e9cc0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1416e9cc0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1416e9cc0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1416e9cc0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1416e9cc0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1416e9cc0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1416e9cc0), entry, sizeof(ScatterEntry_1416e9cc0));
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
}   // namespace f4m_1416e9cc0

// @f4 0x1416e9e20
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>,   bstscattertable.h:1058
namespace f4m_1416e9e30 {
struct ScatterTableEntry;

struct FUN_1416e9e30_Table {
    uint8_t base[0x20];
    ScatterTableEntry* entries;
};

struct FUN_1416e9e30_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC(FUN_1416e9e30_Hash* result, uint64_t key, int seed);
bool BSTScatterTableKernel_SetAt_2(FUN_1416e9e30_Table* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, const uint64_t* extra);
void BSTScatterTableBase_Rehash(FUN_1416e9e30_Table* table);

// Hashes the key and inserts it into the scatter table, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(FUN_1416e9e30_Table* table, const uint64_t* key, const uint64_t* value, const uint64_t* extra)
{
    FUN_1416e9e30_Hash result;
    BSCRC32_GenerateCRC(&result, *key, 0);
    uint32_t hash = result.value;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, hash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1416e9e30

// @f4 0x1416e9eb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTArray<BSFixedString,BSTArrayHeapAllocator> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatter   bstscattertable.h:1058
namespace f4m_1416e9ec0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1416e9ec0
