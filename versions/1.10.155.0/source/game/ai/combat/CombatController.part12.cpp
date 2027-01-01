#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "BSTArray_inst.h"
#include <new>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSPathingLocation.h"
#include "AITimer.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include <string.h>
#include "BSTSmallArrayHeapAllocator_48.h"
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x1408a6840
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:438
namespace f4m_1408a6850 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntrya6850
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntrya6850* m_next;     // 10

	ScatterEntrya6850(const BSFixedString& a_key, void* const& a_value, ScatterEntrya6850* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntrya6850* a_entry, ScatterEntrya6850* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTablea6850
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntrya6850* m_eolPtr;   // 10

	ScatterEntrya6850* BSTScatterTableKernel_GetNewEntry(ScatterEntrya6850* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntrya6850* Find(ScatterEntrya6850* a_start, const BSFixedString& a_key) const
	{
		ScatterEntrya6850* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntrya6850* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTablea6850::BSTScatterTableKernel_SetAt(ScatterEntrya6850* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntrya6850* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntrya6850(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntrya6850* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntrya6850* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntrya6850* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntrya6850* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntrya6850), entry, sizeof(ScatterEntrya6850));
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
}   // namespace f4m_1408a6850

// @f4 0x1408a69b0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBehaviorTree const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_1408a69c0 {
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
}   // namespace f4m_1408a69c0
