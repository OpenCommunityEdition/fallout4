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
