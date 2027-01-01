#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x141bc0c40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_141bc0c50 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141bc0c50
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141bc0c50* m_next;     // 10

	ScatterEntry_141bc0c50(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141bc0c50* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_141bc0c50* a_entry, ScatterEntry_141bc0c50* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141bc0c50
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141bc0c50* m_eolPtr;   // 10

	ScatterEntry_141bc0c50* BSTScatterTableKernel_GetNewEntry(ScatterEntry_141bc0c50* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141bc0c50* Find(ScatterEntry_141bc0c50* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141bc0c50* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_141bc0c50* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141bc0c50::BSTScatterTableKernel_SetAt(ScatterEntry_141bc0c50* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141bc0c50* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141bc0c50(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141bc0c50* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141bc0c50* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141bc0c50* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141bc0c50* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141bc0c50), entry, sizeof(ScatterEntry_141bc0c50));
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
}   // namespace f4m_141bc0c50

// @f4 0x141bc0db0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_141bc0dc0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141bc0dc0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141bc0dc0* m_next;     // 10

	ScatterEntry_141bc0dc0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141bc0dc0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_141bc0dc0* a_entry, ScatterEntry_141bc0dc0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141bc0dc0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141bc0dc0* m_eolPtr;   // 10

	ScatterEntry_141bc0dc0* BSTScatterTableKernel_GetNewEntry_2(ScatterEntry_141bc0dc0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141bc0dc0* Find(ScatterEntry_141bc0dc0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141bc0dc0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_2(ScatterEntry_141bc0dc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141bc0dc0::BSTScatterTableKernel_SetAt_2(ScatterEntry_141bc0dc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141bc0dc0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141bc0dc0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141bc0dc0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141bc0dc0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141bc0dc0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141bc0dc0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141bc0dc0), entry, sizeof(ScatterEntry_141bc0dc0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_2(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_141bc0dc0

// @f4 0x141bc0f20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1058
namespace f4m_141bc0f30 {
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
}   // namespace f4m_141bc0f30

// @f4 0x141bc0fb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1058
namespace f4m_141bc0fc0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_141bc0fc0
