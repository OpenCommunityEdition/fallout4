#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <stdint.h>
#include <emmintrin.h>
#include <new>
#include "Setting.h"
#include "NiRefObject.h"
#include <windows.h>
#include "MemoryManager.h"
#include <atomic>
#include <stddef.h>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSSimpleList.h"
#include <stdlib.h>
#include <math.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ad5950
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:606
namespace f4m_141ad5960 {
struct ScatterTableEntry141ad5960
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141ad5960* next;
};

struct ScatterTable141ad5960
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad5960* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141ad5960(ScatterTable141ad5960* table, ScatterTableEntry141ad5960* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad5960* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad5960* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141ad5960* next = entry->next;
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
}   // namespace f4m_141ad5960

// @f4 0x141ad5a20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:606
namespace f4m_141ad5a30 {
struct ScatterTableEntry141ad5a30
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141ad5a30* next;
};

struct ScatterTable141ad5a30
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad5a30* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141ad5a30(ScatterTable141ad5a30* table, ScatterTableEntry141ad5a30* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad5a30* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad5a30* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141ad5a30* next = entry->next;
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
}   // namespace f4m_141ad5a30

// @f4 0x141ad5af0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:606
namespace f4m_141ad5b00 {
struct HandleMapEntry
{
    uint32_t key;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t growthLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    HandleMapEntry* chainEnd;
};

struct RemovalOutput
{
    void** destination;

    void Store(void* value) const { *destination = value; }
};

bool BSTScatterTableKernel_ConditionalRemoveAt_2(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t& key, const RemovalOutput& output)
{
    bool removed = false;
    if (entries)
    {
        HandleMapEntry* entry = entries + ((map->capacity - 1) & hash);
        if (entry->next)
        {
            HandleMapEntry* previous = 0;
            do
            {
                if (entry->key == key)
                {
                    removed = true;
                    output.Store(entry->value);
                    HandleMapEntry* next = entry->next;
                    if (next == map->chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = map->chainEnd;
                        }
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++map->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5b00

// @f4 0x141ad5e70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:606
namespace f4m_141ad5e80 {
struct RefObj_141ad5e80 {
    virtual ~RefObj_141ad5e80();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_141ad5e80 {
    RefObj_141ad5e80* ptr;

    __forceinline ~NiPtr_141ad5e80() {
        RefObj_141ad5e80* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

    __forceinline NiPtr_141ad5e80& operator=(const NiPtr_141ad5e80& o) {
        RefObj_141ad5e80* old = ptr;
        RefObj_141ad5e80* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry_141ad5e80 {
    uint32_t key;
    NiPtr_141ad5e80 value;
    ScatterEntry_141ad5e80* next;

    __forceinline ~ScatterEntry_141ad5e80() {
        next = 0;
    }
};

struct ExtractFunctor_141ad5e80 {
    NiPtr_141ad5e80* outValue;
};

struct ScatterTable_141ad5e80 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ad5e80* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_141ad5e80* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_141ad5e80* pred);
};

// src: PC_PDB_2019 0x141ad5e80
bool ScatterTable_141ad5e80::ConditionalRemoveAt(ScatterEntry_141ad5e80* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_141ad5e80* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_141ad5e80* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_141ad5e80* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_141ad5e80* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_141ad5e80();
                    } else {
                        cur->~ScatterEntry_141ad5e80();
                        memcpy_s(cur, sizeof(ScatterEntry_141ad5e80), next, sizeof(ScatterEntry_141ad5e80));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ad5e80

// @f4 0x141ad5fc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:606
namespace f4m_141ad5fd0 {
struct ScatterTableEntry141ad5fd0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry141ad5fd0* next;
};

struct ScatterTable141ad5fd0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad5fd0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_141ad5fd0(ScatterTable141ad5fd0* table, ScatterTableEntry141ad5fd0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad5fd0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad5fd0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141ad5fd0* next = entry->next;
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
}   // namespace f4m_141ad5fd0

// @f4 0x141ad6270
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:606
namespace f4m_141ad6280 {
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
bool ScatterTable64_Remove_141ad6280(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_141ad6280

// @f4 0x141ad6340
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:606
namespace f4m_141ad6350 {
struct ScatterTableEntry141ad6350
{
    uint64_t key;
    uint64_t value[2];
    ScatterTableEntry141ad6350* next;
};

struct ScatterTable141ad6350
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ad6350* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_141ad6350(ScatterTable141ad6350* table, ScatterTableEntry141ad6350* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ad6350* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ad6350* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141ad6350* next = entry->next;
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
}   // namespace f4m_141ad6350

// @f4 0x141ad7e60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:342
namespace f4m_141ad7e70 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_141ad7e70

// @f4 0x141ad7ed0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:342
namespace f4m_141ad7ee0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_141ad7ee0

// @f4 0x141ad9a40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_141ad9a50 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141ad9a50

// @f4 0x141ad9bb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:438
namespace f4m_141ad9bc0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141ad9bc0

// @f4 0x141ada920
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:438
namespace f4m_141ada930 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_11(BSTScatterTable* table, ScatterTableEntry* entries);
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_11(this, entries);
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
}   // namespace f4m_141ada930

// @f4 0x141adae30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1058
namespace f4m_141adae40 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_141adae40

// @f4 0x141adaec0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1058
namespace f4m_141adaed0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_141adaed0

// @f4 0x141adaf50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1058
namespace f4m_141adaf60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_4(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_4(object);
}
}   // namespace f4m_141adaf60

// @f4 0x141adb220
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1058
namespace f4m_141adb230 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_10(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_9(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_8(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_10(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_9(object);
}
}   // namespace f4m_141adb230

// @f4 0x141adb340
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1058
namespace f4m_141adb350 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_11(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_11(table);
    }
}
}   // namespace f4m_141adb350

// @f4 0x141adb3d0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocat   bstscattertable.h:1058
namespace f4m_141adb3e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_11(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141adb3e0

// @f4 0x141adb460
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1058
namespace f4m_141adb470 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_12(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_12(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_12(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_12(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_12(table);
    }
}
}   // namespace f4m_141adb470

// @f4 0x141adf3b0
// BSTScatterTableEntry<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_141adf3c0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// A 32-bit value, a reference-counted pointer at +8 and a pointer-sized value at +0x10; BSTScatterTableEntry_op_assign_3 is its copy
// assignment: the first value, the pointer as a counted assignment written out (new reference taken before the old
// one is dropped), then the last value; returns *this.
struct ValuePointerValuedf3c0
{
	unsigned int           m_first;   // 00
	NiPointer<NiRefObject> m_object;  // 08
	void*                  m_last;    // 10

	ValuePointerValuedf3c0& BSTScatterTableEntry_op_assign_3(const ValuePointerValuedf3c0& a_source);
};

ValuePointerValuedf3c0& ValuePointerValuedf3c0::BSTScatterTableEntry_op_assign_3(const ValuePointerValuedf3c0& a_source)
{
	m_first = a_source.m_first;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_source.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_last = a_source.m_last;
	return *this;
}
}   // namespace f4m_141adf3c0

// @f4 0x141ae0190
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:137
namespace f4m_141ae01a0 {
struct RefCountedObject_141ae01a0 {
    virtual void unk00();
    virtual void Release();

    long refCount;     
};

struct RefHandle_141ae01a0 {
    RefCountedObject_141ae01a0* object;
};

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call_3(RefHandle_141ae01a0** handle, void* unused, RefCountedObject_141ae01a0** source)
{
    RefHandle_141ae01a0* holder = *handle;
    RefCountedObject_141ae01a0* incoming = *source;
    RefCountedObject_141ae01a0* current = holder->object;

    if (current != incoming) {
        if (incoming != 0) {
            _InterlockedIncrement(&incoming->refCount);
        }
        holder->object = incoming;
        if (current != 0) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->Release();
            }
        }
    }
    return true;
}
}   // namespace f4m_141ae01a0

// @f4 0x141ae17d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae17e0 {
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
}   // namespace f4m_141ae17e0

// @f4 0x141ae1820
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1830 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1830

// @f4 0x141ae1870
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1880 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1880

// @f4 0x141ae1a00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1a10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_8(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1a10

// @f4 0x141ae1aa0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1ab0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_10(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1ab0

// @f4 0x141ae1af0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1b00 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_11(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1b00

// @f4 0x141ae1b40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141ae1b50 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_12(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141ae1b50

// @f4 0x141ae3340
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSMultisound *,BSTDefaultScatterTable<unsigned int,BSMultisound *> > >::GetAt   bsthashmap.h:211
namespace f4m_141ae3350 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_3(void*);

void BSTHashMapBase_GetAt_2(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_3(&apArg1->m8);
}
}   // namespace f4m_141ae3350

// @f4 0x141ae3350
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSSoundInfo *,BSTDefaultScatterTable<unsigned int,BSSoundInfo *> > >::GetAt   bsthashmap.h:211
namespace f4m_141ae3360 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_4(void*);

void BSTHashMapBase_GetAt_3(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_4(&apArg1->m8);
}
}   // namespace f4m_141ae3360

// @f4 0x141ae33f0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<NiAVObject>,BSTDefaultScatterTable<unsigned int,NiPointer<NiAVObject> > > >::GetAt   bsthashmap.h:211
namespace f4m_141ae3400 {
// BSTHashMapBase_GetAt_7: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_141ae3400
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_11(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_141ae3400
{
	void*           vtbl;   // 00
	Table_141ae3400 table;  // 08

	void BSTHashMapBase_GetAt_7(const uint32_t& a_key, void* a_value);
};
void Owner_141ae3400::BSTHashMapBase_GetAt_7(const uint32_t& a_key, void* a_value)
{
	Table_141ae3400* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_11(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141ae3400

// @f4 0x141ae3510
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:301
namespace f4m_141ae3520 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_13(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_13(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141ae3520

// @f4 0x141ae3570
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:301
namespace f4m_141ae3580 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_14(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_14(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141ae3580

// @f4 0x141ae3800
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator   bstscattertable.h:301
namespace f4m_141ae3810 {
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

    TableEntry* BSTScatterTableKernel_GetAt_20(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_20(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141ae3810

// @f4 0x141ae3a60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1133
namespace f4m_141ae3a70 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_141ae3a70
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_141ae3a70* next;
};

struct HashMap_141ae3a70
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_141ae3a70* sentinel;
    uint64_t unk18;
    HashMapEntry_141ae3a70* entries;
};

bool BSTScatterTableBase_GetAtImpl_3(const HashMap_141ae3a70* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_141ae3a70* found = 0;
    if (a_map->entries) {
        const HashMapEntry_141ae3a70* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_141ae3a70

// @f4 0x141ae3af0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1133
namespace f4m_141ae3b00 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_141ae3b00
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_141ae3b00* next;
};

struct HashMap_141ae3b00
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_141ae3b00* sentinel;
    uint64_t unk18;
    HashMapEntry_141ae3b00* entries;
};

bool BSTScatterTableBase_GetAtImpl_4(const HashMap_141ae3b00* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_141ae3b00* found = 0;
    if (a_map->entries) {
        const HashMapEntry_141ae3b00* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_141ae3b00

// @f4 0x141ae3db0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1133
namespace f4m_141ae3dc0 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Table_141ae3dc0
{
    char pad00[0x20];
    void* entries;                  // 0x20
};

bool BSTScatterTableKernel_GetAt_11(Table_141ae3dc0* table, void* entries, uint32_t hash, const uint32_t* key, void** out);

bool BSTScatterTableBase_GetAtImpl_9(Table_141ae3dc0* table, const uint32_t* key, void** out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_GetAt_11(table, table->entries, hash, key, out);
}
}   // namespace f4m_141ae3dc0

// @f4 0x141ae3ea0
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1133
namespace f4m_141ae3eb0 {
class BSISoundOutputModel
{
public:
    void* vtable;
};

struct ScatterEntry141ae3eb0
{
    const BSISoundOutputModel* key;
    float value;
    ScatterEntry141ae3eb0* next;
};

struct ScatterTable141ae3eb0
{
    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x8];
    ScatterEntry141ae3eb0* sentinel;
    uint8_t pad18[0x8];
    ScatterEntry141ae3eb0* entries;

    bool GetAtImpl(const BSISoundOutputModel* const& aKey, float& aValue) const;
};

extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, const void* key, uint32_t seed);

// src: PC_PDB_2019 0x141ae3eb0
bool ScatterTable141ae3eb0::GetAtImpl(const BSISoundOutputModel* const& aKey, float& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    ScatterEntry141ae3eb0* found = 0;
    ScatterEntry141ae3eb0* entry = entries;
    if (entry)
    {
        entry += static_cast<size_t>((capacity - 1) & hash);
        if (entry)
        {
            if (entry->next)
            {
                const BSISoundOutputModel* target = aKey;
                do
                {
                    if (entry->key == target)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace f4m_141ae3eb0

// @f4 0x141ae3fe0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1133
namespace f4m_141ae3ff0 {
class NiAVObject;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);
}

struct ScatterEntry
{
    const NiAVObject* key;      // 0x00
    NiPoint3 value;             // 0x08
    unsigned int pad14;         // 0x14
    ScatterEntry* next;         // 0x18
};

struct ScatterTable
{
    unsigned int pad00;         // 0x00
    unsigned int uiSize;        // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;    // 0x0c
    ScatterEntry* terminator;   // 0x10
    unsigned __int64 pad18;     // 0x18
    ScatterEntry* entries;      // 0x20

    bool BSTScatterTableBase_GetAtImpl_12(const NiAVObject* const& aKey, NiPoint3& aValue) const; // src: PC_PDB_2019 0x141ae3ff0
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_12(const NiAVObject* const& aKey, NiPoint3& aValue) const // src: PC_PDB_2019 0x141ae3ff0
{
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)aKey, 0u);

    ScatterEntry* found = nullptr;
    ScatterEntry* entries = this->entries;
    if (entries != nullptr)
    {
        ScatterEntry* entry = &entries[crc & (this->uiSize - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != nullptr && entry != this->terminator);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        float* destination = &aValue.x;
        const float* source = &found->value.x;
        destination[0] = source[0];
        destination[1] = source[1];
        destination[2] = source[2];
    }
    return result;
}
}   // namespace f4m_141ae3ff0

// @f4 0x141ae4500
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:236
namespace f4m_141ae4510 {
// BSTScatterTableEntry<uint, BSGameSound*>: one slot of the hash table.
struct UintBSGameSoundEntry {
    uint32_t key;
    void* value;
    UintBSGameSoundEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSGameSound*: the counts of a hash table.
struct UintBSGameSoundEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSGameSoundEntry* GetNewEntry(UintBSGameSoundEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSGameSoundEntry* UintBSGameSoundEntryKernel::GetNewEntry(UintBSGameSoundEntry* entries)
{
    UintBSGameSoundEntry* entry = nullptr;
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
}   // namespace f4m_141ae4510

// @f4 0x141ae4560
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_141ae4570 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    if (table->freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        --table->freeCount;
    }
    return freeEntry;
}
}   // namespace f4m_141ae4570

// @f4 0x141ae45c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:236
namespace f4m_141ae45d0 {
// BSTScatterTableEntry<uint, BSSoundInfo*>: one slot of the hash table.
struct UintBSSoundInfoEntry {
    uint32_t key;
    void* value;
    UintBSSoundInfoEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSSoundInfo*: the counts of a hash table.
struct UintBSSoundInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSSoundInfoEntry* GetNewEntry(UintBSSoundInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSSoundInfoEntry* UintBSSoundInfoEntryKernel::GetNewEntry(UintBSSoundInfoEntry* entries)
{
    UintBSSoundInfoEntry* entry = nullptr;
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
}   // namespace f4m_141ae45d0

// @f4 0x141ae4790
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:236
namespace f4m_141ae47a0 {
// BSTScatterTableEntry<uint, NiPointer<NiAVObject>>: one slot of the hash table.
struct UintNiPointerNiAVObjectEntry {
    uint32_t key;
    void* value;
    UintNiPointerNiAVObjectEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<NiAVObject>: the counts of a hash table.
struct UintNiPointerNiAVObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerNiAVObjectEntry* GetNewEntry(UintNiPointerNiAVObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerNiAVObjectEntry* UintNiPointerNiAVObjectEntryKernel::GetNewEntry(UintNiPointerNiAVObjectEntry* entries)
{
    UintNiPointerNiAVObjectEntry* entry = nullptr;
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
}   // namespace f4m_141ae47a0

// @f4 0x141ae4850
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator   bstscattertable.h:236
namespace f4m_141ae4860 {
// BSTScatterTableEntry<BSISoundOutputModel*, float>: one slot of the hash table.
struct BSISoundOutputModelFloatEntry {
    void* key;
    float value;
    BSISoundOutputModelFloatEntry* next;
};

// BSTScatterTableKernel for keys BSISoundOutputModel* and values float: the counts of a hash table.
struct BSISoundOutputModelFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSISoundOutputModelFloatEntry* GetNewEntry(BSISoundOutputModelFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSISoundOutputModelFloatEntry* BSISoundOutputModelFloatEntryKernel::GetNewEntry(BSISoundOutputModelFloatEntry* entries)
{
    BSISoundOutputModelFloatEntry* entry = nullptr;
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
}   // namespace f4m_141ae4860

// @f4 0x141ae48b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:236
namespace f4m_141ae48c0 {
// BSTScatterTableEntry<NiAVObject*, BSISoundOutputModel*>: one slot of the hash table.
struct NiAVObjectBSISoundOutputModelEntry {
    void* key;
    void* value;
    NiAVObjectBSISoundOutputModelEntry* next;
};

// BSTScatterTableKernel for keys NiAVObject* and values BSISoundOutputModel*: the counts of a hash table.
struct NiAVObjectBSISoundOutputModelEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiAVObjectBSISoundOutputModelEntry* GetNewEntry(NiAVObjectBSISoundOutputModelEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiAVObjectBSISoundOutputModelEntry* NiAVObjectBSISoundOutputModelEntryKernel::GetNewEntry(NiAVObjectBSISoundOutputModelEntry* entries)
{
    NiAVObjectBSISoundOutputModelEntry* entry = nullptr;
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
}   // namespace f4m_141ae48c0

// @f4 0x141ae4910
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:236
namespace f4m_141ae4920 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_13(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_141ae4920

// @f4 0x141ae4c30
// BSTScatterTableDefaultHashPolicy<BSISoundCategory *>::Hash   bstscattertable.h:1634
namespace f4m_141ae4c40 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141ae4c40

// @f4 0x141ae4c50
// BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>::Hash   bstscattertable.h:1634
namespace f4m_141ae4c60 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_2(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141ae4c60

// @f4 0x141ae4c70
// BSTScatterTableDefaultHashPolicy<NiAVObject const *>::Hash   bstscattertable.h:1634
namespace f4m_141ae4c80 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_3(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141ae4c80

// @f4 0x141ae4c90
// BSTScatterTableDefaultHashPolicy<enum BSISoundCategoryUtils::FadeType>::Hash   bstscattertable.h:1634
namespace f4m_141ae4ca0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_Hash_4(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_141ae4ca0

// @f4 0x141ae70e0
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:916
namespace f4m_141ae70f0 {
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
void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_23(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_11(ScatterTable* table)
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
			BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_23(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141ae70f0

// @f4 0x141ae71f0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocat   bstscattertable.h:916
namespace f4m_141ae7200 {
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
void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_24(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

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
			BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_24(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141ae7200

// @f4 0x141ae7300
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:916
namespace f4m_141ae7310 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(uint32_t& hash, const void* key, uint32_t seed);

struct ScatterEntry
{
    const void* key;
    uint64_t value08;
    uint64_t value10;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    bool BSTScatterTableKernel_SetAt_25(ScatterEntry* table, uint32_t hash, const ScatterEntry* entry);
    void BSTScatterTableBase_Rehash_12();
};

// Doubles the table (eight entries when empty) and re-inserts every used entry.
void ScatterTable::BSTScatterTableBase_Rehash_12()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(ScatterEntry) * newCapacity, 0, false));
    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;
    if (newEntries) {
        ScatterEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        while (remaining) {
            entry->next = 0;
            ++entry;
            --remaining;
        }
    }
    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_25(entries, hash, entry);
            }
            ++entry;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae7310

// @f4 0x141ae76a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSGameSound *,BSTDefaultScatterTable<unsigned int,BSGameSound *> > >::Remove   bsthashmap.h:238
namespace f4m_141ae76b0 {
struct UnkMap_141ae76b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141ae76b0
{
    uint64_t unk00;
    UnkMap_141ae76b0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_141ae76b0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_141ae76b0* a_this, const uint32_t* a_key)
{
    UnkMap_141ae76b0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae76b0

// @f4 0x141ae7790
// BSTHashMapBase<BSTHashMapTraits<NiAVObject const *,BSISoundOutputModel const *,BSTDefaultScatterTable<NiAVObject const *,BSISoundOutputModel const *> > >::Remove   bsthashmap.h:238
namespace f4m_141ae77a0 {
struct UnkTable_141ae77a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141ae77a0
{
    uint64_t unk00;
    UnkTable_141ae77a0 table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_6(UnkTable_141ae77a0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_4(UnkOwner_141ae77a0* owner, uint64_t* key)
{
    UnkTable_141ae77a0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_6(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141ae77a0

// @f4 0x141ae77e0
// BSTHashMapBase<BSTHashMapTraits<NiAVObject const *,NiPoint3,BSTDefaultScatterTable<NiAVObject const *,NiPoint3> > >::Remove   bsthashmap.h:238
namespace f4m_141ae77f0 {
struct UnkTable_141ae77f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141ae77f0
{
    uint64_t unk00;
    UnkTable_141ae77f0 table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_7(UnkTable_141ae77f0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_5(UnkOwner_141ae77f0* owner, uint64_t* key)
{
    UnkTable_141ae77f0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_7(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141ae77f0

// @f4 0x141ae7850
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:691
namespace f4m_141ae7860 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_141ae7860

// @f4 0x141ae78b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:691
namespace f4m_141ae78c0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_6(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_4(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_6(self, a, b, c, scratch);
}
}   // namespace f4m_141ae78c0

// @f4 0x141ae78d0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:691
namespace f4m_141ae78e0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_7(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_5(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_7(self, a, b, c, scratch);
}
}   // namespace f4m_141ae78e0

// @f4 0x141ae78f0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSGameSound *,BSTDefaultScatterTable<unsigned int,BSGameSound *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141ae7900 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7900
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_8(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7900
{
	void*           vtbl;   // 00
	Table_141ae7900 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7900::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_141ae7900* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_8(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7900

// @f4 0x141ae7950
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSMultisound *,BSTDefaultScatterTable<unsigned int,BSMultisound *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141ae7960 {
// BSTHashMapBase_RemoveAt_2: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7960
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_9(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7960
{
	void*           vtbl;   // 00
	Table_141ae7960 table;  // 08

	void BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7960::BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value)
{
	Table_141ae7960* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_9(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7960

// @f4 0x141ae79b0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSSoundInfo *,BSTDefaultScatterTable<unsigned int,BSSoundInfo *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141ae79c0 {
// BSTHashMapBase_RemoveAt_3: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae79c0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae79c0
{
	void*           vtbl;   // 00
	Table_141ae79c0 table;  // 08

	void BSTHashMapBase_RemoveAt_3(const uint32_t& a_key, void* a_value);
};
void Owner_141ae79c0::BSTHashMapBase_RemoveAt_3(const uint32_t& a_key, void* a_value)
{
	Table_141ae79c0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae79c0

// @f4 0x141ae7ad0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<NiAVObject>,BSTDefaultScatterTable<unsigned int,NiPointer<NiAVObject> > > >::RemoveAt   bsthashmap.h:228
namespace f4m_141ae7ae0 {
// BSTHashMapBase_RemoveAt_6: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7ae0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7ae0
{
	void*           vtbl;   // 00
	Table_141ae7ae0 table;  // 08

	void BSTHashMapBase_RemoveAt_6(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7ae0::BSTHashMapBase_RemoveAt_6(const uint32_t& a_key, void* a_value)
{
	Table_141ae7ae0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7ae0

// @f4 0x141ae7bb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:681
namespace f4m_141ae7bc0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_8(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_8(a, b, c, d, &value);
}
}   // namespace f4m_141ae7bc0

// @f4 0x141ae7be0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:681
namespace f4m_141ae7bf0 {
struct Handle_141ae7bf0
{
    Handle_141ae7bf0(uint64_t value) : value(value) {}

    uint64_t value;
};

void* BSTScatterTableKernel_ConditionalRemoveAt_9(void* a1, void* a2, void* a3, void* a4, const Handle_141ae7bf0& handle);

// Forwards to the form that takes the last argument by reference.
void* BSTScatterTableKernel_RemoveAt_2(void* a1, void* a2, void* a3, void* a4, uint64_t handle)
{
    return BSTScatterTableKernel_ConditionalRemoveAt_9(a1, a2, a3, a4, handle);
}
}   // namespace f4m_141ae7bf0

// @f4 0x141ae7c10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:681
namespace f4m_141ae7c20 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_3(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_2(a, b, c, d, &value);
}
}   // namespace f4m_141ae7c20

// @f4 0x141ae7ca0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:681
namespace f4m_141ae7cb0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_6(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_141ae7cb0

// @f4 0x141ae7cd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1150
namespace f4m_141ae7ce0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_8(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_8(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae7ce0

// @f4 0x141ae7d30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1150
namespace f4m_141ae7d40 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_9(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl_2(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_9(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae7d40

// @f4 0x141ae7d90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1150
namespace f4m_141ae7da0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_2(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl_3(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae7da0

// @f4 0x141ae8090
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1442
namespace f4m_141ae80a0 {
extern "C" {
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, int seed);
    void BSTScatterTableEntry_op_assign_3(void* dst, const void* src);
}

struct ValObj_141ae80a0 {
    void (**vtbl)(...);
    volatile long uiRefCount;
    void Destroy() {
        reinterpret_cast<void (*)(ValObj_141ae80a0*)>(vtbl[1])(this);
    }
};
struct Entry_141ae80a0 {
    uint32_t key;
    uint32_t pad04;
    ValObj_141ae80a0* val;
    Entry_141ae80a0* next;
};

struct Iter_141ae80a0 {
    Entry_141ae80a0* cur;
    Entry_141ae80a0* end;
};

struct Table_141ae80a0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_141ae80a0* sentinel;
    uint64_t pad18;
    Entry_141ae80a0* entries;

    Iter_141ae80a0 RemoveAtImpl(Iter_141ae80a0 pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x141ae80a0
Iter_141ae80a0 Table_141ae80a0::RemoveAtImpl(Iter_141ae80a0 pos)
{
    Entry_141ae80a0* cur = pos.cur;
    if (cur) {
        Entry_141ae80a0* next = cur->next;
        if (next) {
            Entry_141ae80a0* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                Entry_141ae80a0* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSTScatterTableEntry_op_assign_3(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            ValObj_141ae80a0* v = toFree->val;
            toFree->next = 0;
            if (v && _InterlockedDecrement(&v->uiRefCount) == 0) {
                v->Destroy();
            }
            ++freeCount;
        }
        bool go = true;
        Entry_141ae80a0* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_141ae80a0 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_141ae80a0

// @f4 0x141ae8190
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1150
namespace f4m_141ae81a0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl_8(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae81a0

// @f4 0x141ae8670
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1159
namespace f4m_141ae8680 {
struct UnkMap_141ae8680
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_141ae8680* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_141ae8680* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141ae8680

// @f4 0x141ae8760
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocat   bstscattertable.h:1159
namespace f4m_141ae8770 {
struct HashMap_141ae8770
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_6(HashMap_141ae8770* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_4(HashMap_141ae8770* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_6(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae8770

// @f4 0x141ae87b0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1159
namespace f4m_141ae87c0 {
struct HashMap_141ae87c0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_7(HashMap_141ae87c0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_5(HashMap_141ae87c0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_7(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae87c0

// @f4 0x141ae8e60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:370
namespace f4m_141ae8e70 {
struct ScatterEntry
{
    uint32_t key;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_14(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_141ae8e70

// @f4 0x141ae8fb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_141ae8fc0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_15(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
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
}   // namespace f4m_141ae8fc0

// @f4 0x141ae9100
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:370
namespace f4m_141ae9110 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_16(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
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
}   // namespace f4m_141ae9110

// @f4 0x141ae97d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:370
namespace f4m_141ae97e0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_8(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_21(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_8(table, entries);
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
}   // namespace f4m_141ae97e0

// @f4 0x141ae9a70
// BSTScatterTableKernel<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator   bstscattertable.h:370
namespace f4m_141ae9a80 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_10(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_23(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_10(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141ae9a80

// @f4 0x141ae9bc0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAlloc   bstscattertable.h:370
namespace f4m_141ae9bd0 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_11(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_24(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_11(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141ae9bd0

// @f4 0x141ae9d10
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:370
namespace f4m_141ae9d20 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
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

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_25(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141ae9d20

// @f4 0x141aea120
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSGameSound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1077
namespace f4m_141aea130 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141aea130* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_141aea130* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_14(HashMap_141aea130* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_141aea130

// @f4 0x141aea1b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSMultisound *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1077
namespace f4m_141aea1c0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea1c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_141aea1c0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_141aea1c0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_15(HashMap_141aea1c0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_141aea1c0

// @f4 0x141aea240
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSSoundInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1077
namespace f4m_141aea250 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea250
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_141aea250* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_4(HashMap_141aea250* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_16(HashMap_141aea250* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_4(map);
    }
}
}   // namespace f4m_141aea250

// @f4 0x141aea510
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1077
namespace f4m_141aea520 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141aea520
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_10(HashMap_141aea520* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_9(HashMap_141aea520* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_21(HashMap_141aea520* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_10(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_9(map);
    }
}
}   // namespace f4m_141aea520

// @f4 0x141aea630
// BSTScatterTableBase<BSTScatterTableTraits<BSISoundOutputModel const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSISoundOutputModel const *>,BSTScatterTableHeapAllocator<B   bstscattertable.h:1077
namespace f4m_141aea640 {
struct HashMap_141aea640
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_141aea640* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_11(HashMap_141aea640* map);

void BSTScatterTableBase_SetAtImpl_23(HashMap_141aea640* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_11(map);
}
}   // namespace f4m_141aea640

// @f4 0x141aea6c0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,BSISoundOutputModel const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocat   bstscattertable.h:1077
namespace f4m_141aea6d0 {
struct MapEntry
{
    const void* key;
    void* value;
    MapEntry* next;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, const void* key, uint32_t seed);

struct PointerTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    MapEntry* chainEnd;
    void* allocator;
    MapEntry* entries;

    bool BSTScatterTableKernel_SetAt(MapEntry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void BSTScatterTableBase_Rehash();
    void BSTScatterTableBase_SetAtImpl_24(const void* const& key, void* const& value);
};

void PointerTable::BSTScatterTableBase_SetAtImpl_24(const void* const& key, void* const& value)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_2(&hashValue, key, 0);
    const uint32_t hash = hashValue;

    bool inserted;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, &inserted))
    {
        BSTScatterTableBase_Rehash();
    }
}
}   // namespace f4m_141aea6d0

// @f4 0x141aea750
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject const *,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject const *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1077
namespace f4m_141aea760 {
struct HashMap_141aea760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_12(HashMap_141aea760* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_12(HashMap_141aea760* map);

void BSTScatterTableBase_SetAtImpl_25(HashMap_141aea760* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_12(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_12(map);
}
}   // namespace f4m_141aea760
