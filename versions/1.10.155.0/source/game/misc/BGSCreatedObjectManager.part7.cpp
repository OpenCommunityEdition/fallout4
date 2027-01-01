#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "Setting.h"
#include <stdint.h>
#include <cstdint>

// @f4 0x140d18140
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:1133
namespace f4m_140d18150 {
// Computes the hash of a 32-bit key into an out parameter.
extern void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);

// One slot of the hash table: a 4-byte key, a 16-byte value and the next
// slot in the same bucket.
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t hash;       // +0x04
    void*    first;      // +0x08
    void*    second;     // +0x10
    HashEntry* next;     // +0x18
};

struct HashTable {
    uint32_t size;       // +0x00
    uint32_t capacity;   // +0x04
    uint32_t freeCount;  // +0x08
    uint32_t unk0C;      // +0x0C
    HashEntry* end;      // +0x10
    uint32_t unk18;      // +0x18
    uint32_t unk1C;      // +0x1C
    HashEntry* entries;  // +0x20
};

struct HashValue {
    void* first;
    void* second;
};

bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t& key, HashValue* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool ok = found != 0;
    if (ok) {
        out->first = found->first;
        out->second = found->second;
    }
    return ok;
}
}   // namespace f4m_140d18150

// @f4 0x140d18800
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTDefaultScatterTable<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140d18810 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140d18810
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140d18810
{
	void*           vtbl;   // 00
	Table_140d18810 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_140d18810::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_140d18810* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_140d18810

// @f4 0x140d18860
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:681
namespace f4m_140d18870 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_2(a, b, c, d, &value);
}
}   // namespace f4m_140d18870

// @f4 0x140d18890
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:1150
namespace f4m_140d188a0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140d188a0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_140d188a0::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_140d188a0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_140d188a0
