#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x1410ad3e0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CombatThreat>,BSTDefaultScatterTable<unsigned int,NiPointer<CombatThreat> > > >::GetAt   bsthashmap.h:211
namespace f4m_1410ad3f0 {
// BSTHashMapBase_GetAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1410ad3f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_1410ad3f0
{
	void*           vtbl;   // 00
	Table_1410ad3f0 table;  // 08

	void BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value);
};
void Owner_1410ad3f0::BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value)
{
	Table_1410ad3f0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1410ad3f0

// @f4 0x1410ad4a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1133
namespace f4m_1410ad4b0 {
struct MapEntries;

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Hash map keyed by 32-bit values.
struct HashMap32
{
    uint8_t pad00[0x20];
    MapEntries* entries;  // 0x20

    bool BSTScatterTableBase_GetAtImpl(const uint32_t& key, void* value);
};

bool BSTScatterTableKernel_GetAt(HashMap32* map, MapEntries* entries, uint32_t hash, const uint32_t& key, void* value);

// Hashes the key and runs the table operation with it.
bool HashMap32::BSTScatterTableBase_GetAtImpl(const uint32_t& key, void* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
}
}   // namespace f4m_1410ad4b0

// @f4 0x1410adb50
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CombatThreat>,BSTDefaultScatterTable<unsigned int,NiPointer<CombatThreat> > > >::RemoveAt   bsthashmap.h:228
namespace f4m_1410adb60 {
// BSTHashMapBase_RemoveAt_2: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_1410adb60
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_1410adb60
{
	void*           vtbl;   // 00
	Table_1410adb60 table;  // 08

	void BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value);
};
void Owner_1410adb60::BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value)
{
	Table_1410adb60* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_1410adb60

// @f4 0x1410adbb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:681
namespace f4m_1410adbc0 {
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
}   // namespace f4m_1410adbc0

// @f4 0x1410adce0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CombatThreat>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1150
namespace f4m_1410adcf0 {
struct Table { uint64_t a,b,c,d; void* entries; };
void BSCRC32_GenerateCRC(uint32_t*, uint32_t, uint32_t);
void BSTScatterTableKernel_ConditionalRemoveAt(Table*, void*, uint32_t, uint32_t*, void**);
void BSTScatterTableBase_RemoveAtImpl_2(Table* table, uint32_t* key, void* value) {
 uint32_t hash; BSCRC32_GenerateCRC(&hash, *key, 0);
 void* copy = value; BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &copy);
}
}   // namespace f4m_1410adcf0
