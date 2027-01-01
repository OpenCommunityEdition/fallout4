#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include "MemoryManager.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <stddef.h>
#include <atomic>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "ENUM_FORM_ID.h"
#include "CHUNK_ID.h"
#include "BSSimpleList.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include <string.h>
#include <pshpack1.h>
#include <poppack.h>
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "BSHandleRefObject.h"
#include "NiTransform.h"
#include "BSPointerHandle.h"
#include "NiObject.h"
#include <new>
#include <type_traits>
#include <utility>
#include "BSScrapArray.h"

// @f4 0x1403da630
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<NiNode>,BSTDefaultScatterTable<unsigned int,NiPointer<NiNode> > > >::GetAt   bsthashmap.h:211
namespace f4m_1403da640 {
// BSTHashMapBase_GetAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1403da640
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_5(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_1403da640
{
	void*           vtbl;   // 00
	Table_1403da640 table;  // 08

	void BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value);
};
void Owner_1403da640::BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value)
{
	Table_1403da640* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_5(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403da640

// @f4 0x1403da690
// BSTHashMapBase<BSTHashMapTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTDefaultScatterTable<BSGeometry *,NiPointer<BSFadeNode> > > >::GetAt   bsthashmap.h:211
namespace f4m_1403da6a0 {
struct HashTable;

void BSCRC32_GenerateCRC_2(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        return BSTScatterTableKernel_GetAt_3(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_2(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1403da6a0

// @f4 0x1403daaa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1133
namespace f4m_1403daab0 {
// BSTScatterTableBase_GetAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1403daab0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_5(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_1403daab0::BSTScatterTableBase_GetAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_1403daab0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_5(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403daab0

// @f4 0x1403daaf0
// BSTScatterTableBase<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1133
namespace f4m_1403dab00 {
// BSTScatterTableBase_GetAtImpl_2: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1403dab00
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_3(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_2(void* const& a_key, void* a_value);
};

void Table_1403dab00::BSTScatterTableBase_GetAtImpl_2(void* const& a_key, void* a_value)
{
	Table_1403dab00* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_3(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1403dab00

// @f4 0x1403dabf0
// BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1133
namespace f4m_1403dac00 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1403dac00
{
    uint64_t key;
    uint64_t value;
    HashEntry_1403dac00* next;
};

struct HashMap_1403dac00
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1403dac00* sentinel;
    uint64_t unk18;
    HashEntry_1403dac00* entries;
};

bool BSTScatterTableBase_GetAtImpl_4(HashMap_1403dac00* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_1403dac00* found = nullptr;
    if (map->entries) {
        HashEntry_1403dac00* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1403dac00

// @f4 0x1403de080
// BSTScatterTableBase<BSTScatterTableTraits<bhkPhysicsSystem *,bhkPhysicsSystem *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<bhkPhysicsSystem *>,BSTScatterTableScrapAllocator<BSTSc   bstscattertable.h:1077
namespace f4m_1403de090 {
struct HashMap_1403de090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1403de090* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_1403de090* map);

void BSTScatterTableBase_SetAtImpl_5(HashMap_1403de090* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_1403de090
