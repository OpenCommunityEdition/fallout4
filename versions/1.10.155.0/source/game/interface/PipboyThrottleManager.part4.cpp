#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x140c477a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,IPipboyThrottledValue *,BSTDefaultScatterTable<unsigned int,IPipboyThrottledValue *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140c477b0 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140c477b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140c477b0
{
	void*           vtbl;   // 00
	Table_140c477b0 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_140c477b0::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_140c477b0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c477b0

// @f4 0x140c47800
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:681
namespace f4m_140c47810 {
struct Registry;
struct RegistryEntry;
struct RegistryValue;

struct RemovedValue
{
    RegistryValue** output;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(Registry* registry, RegistryEntry* entries, uint32_t hash,
                   const uint32_t& key, const RemovedValue& callback);

bool BSTScatterTableKernel_RemoveAt(Registry* registry, RegistryEntry* entries, uint32_t hash,
                   const uint32_t& key, RegistryValue** output)
{
    RemovedValue callback = {output};
    return BSTScatterTableKernel_ConditionalRemoveAt(registry, entries, hash, key, callback);
}
}   // namespace f4m_140c47810

// @f4 0x140c47830
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1150
namespace f4m_140c47840 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140c47840
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_140c47840::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_140c47840* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c47840

// @f4 0x140c479f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IPipboyThrottledValue *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1077
namespace f4m_140c47a00 {
uint32_t BSCRC32_GenerateCRC(uint32_t* out, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt(void* table, void* nodes, uint32_t hash, uint32_t* key, void** value, void* slot);
void BSTScatterTableBase_Rehash(void* table);

// Open-addressed class map owned by the pathing factory manager.  src: RTTI
struct ClassMapTable
{
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t unk0C;
    void* unk10;
    void* unk18;
    void* nodes;
};

__forceinline void InsertWithGrow(ClassMapTable* table, uint32_t hash, uint32_t* key, void** value)
{
    bool slot;
    while (!BSTScatterTableKernel_SetAt(table, table->nodes, hash, key, value, &slot))
    {
        BSTScatterTableBase_Rehash(table);
    }
}

void BSTScatterTableBase_SetAtImpl_2(ClassMapTable* table, uint32_t* key, void** value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    InsertWithGrow(table, hash, key, value);
}
}   // namespace f4m_140c47a00
