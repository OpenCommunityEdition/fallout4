#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <atomic>

// @f4 0x1401b19f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,void (__cdecl*)(BGSKeywordFunc::KeywordFunctionParameters const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:438
namespace f4m_1401b1a00 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1401b1a00
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1401b1a00* m_next;     // 10

	ScatterEntry_1401b1a00(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1401b1a00* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1401b1a00* a_entry, ScatterEntry_1401b1a00* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1401b1a00
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1401b1a00* m_eolPtr;   // 10

	ScatterEntry_1401b1a00* BSTScatterTableKernel_GetNewEntry(ScatterEntry_1401b1a00* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1401b1a00* Find(ScatterEntry_1401b1a00* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1401b1a00* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_1401b1a00* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1401b1a00::BSTScatterTableKernel_SetAt(ScatterEntry_1401b1a00* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1401b1a00* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1401b1a00(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1401b1a00* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1401b1a00* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1401b1a00* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1401b1a00* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1401b1a00), entry, sizeof(ScatterEntry_1401b1a00));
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
}   // namespace f4m_1401b1a00

// @f4 0x1401b1b60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,void (__cdecl*)(BGSKeywordFunc::KeywordFunctionParameters const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStrin   bstscattertable.h:1058
namespace f4m_1401b1b70 {
struct HashEntry;
struct EntryValue;
struct InsertResult;
struct HashTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableBase_Rehash();
    bool BSTScatterTableKernel_SetAt(HashEntry* buckets, uint32_t hash, const uint64_t* key,
                      const EntryValue* value, InsertResult* result);
    void BSTScatterTableBase_SetAtImpl(const uint64_t* key, const EntryValue* value, InsertResult* result);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void HashTable::BSTScatterTableBase_SetAtImpl(const uint64_t* key, const EntryValue* value, InsertResult* result)
{
    const uint32_t hash = HashKey(*key);
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, result))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_1401b1b70
