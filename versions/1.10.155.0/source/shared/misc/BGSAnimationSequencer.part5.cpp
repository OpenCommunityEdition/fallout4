#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x14016b8f0
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSActionData *>::BSTScatterTableDefaultKVStorage<BSFixedString,BGSActionData *>   bstscattertable.h:1611
namespace f4m_14016b900 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14016b900

// @f4 0x14016b920
// BSTScatterTableEntry<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_14016b930 {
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
}   // namespace f4m_14016b930

// @f4 0x14016baa0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:209
namespace f4m_14016bab0 {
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
}   // namespace f4m_14016bab0

// @f4 0x14016bce0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BGSActionData *,BSTDefaultScatterTable<BSFixedString,BGSActionData *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_14016bcf0 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_14016bcf0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_14016bcf0
{
	void*           vtbl;   // 00
	Table_14016bcf0 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_14016bcf0::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_14016bcf0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_14016bcf0

// @f4 0x14016bd40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:681
namespace f4m_14016bd50 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_14016bd50

// @f4 0x14016bd70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1150
namespace f4m_14016bd80 {
struct FUN_14016bd80_Table {
    uint8_t base[0x20];
    void* entries;
};

struct FUN_14016bd80_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC(FUN_14016bd80_Hash* result, uint64_t key, int seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(FUN_14016bd80_Table* table, void* entries, uint32_t hash, const uint64_t* key, const uint64_t* value);

// Hashes the key and looks it up in the table's entry storage together with the supplied value.
void* BSTScatterTableBase_RemoveAtImpl(FUN_14016bd80_Table* table, const uint64_t* key, uint64_t value)
{
    FUN_14016bd80_Hash hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint64_t pending = value;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash.value, key, &pending);
}
}   // namespace f4m_14016bd80

// @f4 0x14016bf40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1077
namespace f4m_14016bf50 {
struct HashMap_14016bf50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14016bf50* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14016bf50* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14016bf50* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14016bf50
