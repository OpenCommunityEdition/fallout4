#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include <atomic>
#include <new>
#include <cstdint>
#include "BSScrapArray.h"

// @f4 0x140386710
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned   bstscattertable.h:438
namespace f4m_140386720 {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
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
}   // namespace f4m_140386720

// @f4 0x140386e50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1098
namespace f4m_140386e60 {
// src: PDB 1.10.155 (BSTScatterTableBase for unsigned key/value pairs)
struct LocationScatterTable
{
    char reserved[0x20];
    void* pTable; // src: PDB 1.10.155, +0x20
};

struct NoOpPreviousValueFunctor {};       // src: PDB 1.10.155

unsigned int BSCRC32_GenerateCRC(unsigned int* out, unsigned int value, unsigned int seed); // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
int BSTScatterTableKernel_SetAtIfNotPresent(LocationScatterTable* self, void* table, unsigned int crc, unsigned int* key,
                  const unsigned int* value, NoOpPreviousValueFunctor* functor); // src: PDB 1.10.155 (SetAtIfNotPresent)
void BSTScatterTableBase_Rehash_2(LocationScatterTable* self); // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtIfNotPresentImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtIfNotPresentImpl_2(LocationScatterTable* self, unsigned int* aKey, const unsigned int* aValue,
                   NoOpPreviousValueFunctor* arPreviousValue)
{
    unsigned int aiCRC;
    BSCRC32_GenerateCRC(&aiCRC, *aKey, 0);
    unsigned int v6 = aiCRC;
    int i = BSTScatterTableKernel_SetAtIfNotPresent(self, self->pTable, v6, aKey, aValue, arPreviousValue);
    while ( i == 0 )
    {
        BSTScatterTableBase_Rehash_2(self);
        i = BSTScatterTableKernel_SetAtIfNotPresent(self, self->pTable, v6, aKey, aValue, arPreviousValue);
    }
    return i == 1;
}
}   // namespace f4m_140386e60

// @f4 0x140386ef0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<BSTTuple<unsigned int,unsigned int>,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned i   bstscattertable.h:1058
namespace f4m_140386f00 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_140386f00
