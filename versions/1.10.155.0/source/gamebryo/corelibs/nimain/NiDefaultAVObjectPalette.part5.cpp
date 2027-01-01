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

// @f4 0x141bc1240
// BSTScatterTableDefaultKVStorage<BSFixedString,char const *>::BSTScatterTableDefaultKVStorage<BSFixedString,char const *>   bstscattertable.h:1611
namespace f4m_141bc1250 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141bc1250

// @f4 0x141bc1270
// BSTScatterTableEntry<BSFixedString,char const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,char const *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141bc1280 {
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
}   // namespace f4m_141bc1280

// @f4 0x141bc1b20
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:209
namespace f4m_141bc1b30 {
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
}   // namespace f4m_141bc1b30

// @f4 0x141bc1b70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:209
namespace f4m_141bc1b80 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_14060ee40 {
    void* data;
};

struct Target_14060ee40 {
    BSFixedString_14060ee40 str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_2(Target_14060ee40* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace f4m_141bc1b80

// @f4 0x141bc1dc0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiAVObject *,BSTDefaultScatterTable<BSFixedString,NiAVObject *> > >::GetAt   bsthashmap.h:388
namespace f4m_141bc1dd0 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141bc1dd0

// @f4 0x141bc1e10
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,char const *,BSTDefaultScatterTable<BSFixedString,char const *> > >::GetAt   bsthashmap.h:388
namespace f4m_141bc1e20 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt_2(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141bc1e20

// @f4 0x141bc1eb0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1406
namespace f4m_141bc1ec0 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141bc1ec0

// @f4 0x141bc1ef0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1133
namespace f4m_141bc1f00 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141bc1f00
{
    uint64_t key;
    uint64_t value;
    HashEntry_141bc1f00* next;
};

struct HashMap_141bc1f00
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141bc1f00* sentinel;
    uint64_t unk18;
    HashEntry_141bc1f00* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(HashMap_141bc1f00* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_141bc1f00* found = nullptr;
    if (map->entries) {
        HashEntry_141bc1f00* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_141bc1f00

// @f4 0x141bc1f90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1406
namespace f4m_141bc1fa0 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl_3(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141bc1fa0

// @f4 0x141bc2480
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiAVObject *,BSTDefaultScatterTable<BSFixedString,NiAVObject *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141bc2490 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141bc2490
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_141bc2490
{
	void*           vtbl;   // 00
	Table_141bc2490 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_141bc2490::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_141bc2490* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_141bc2490

// @f4 0x141bc24e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:681
namespace f4m_141bc24f0 {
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
}   // namespace f4m_141bc24f0

// @f4 0x141bc2510
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1150
namespace f4m_141bc2520 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141bc2520
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_141bc2520::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_141bc2520* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_141bc2520

// @f4 0x141bc2960
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiAVObject *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1077
namespace f4m_141bc2970 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed);

struct PointerTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_SetAt(Entry* storage, uint32_t hash, const void* const& key,
                       void* const& value, bool* inserted);
    void BSTScatterTableBase_Rehash();
    void BSTScatterTableBase_SetAtImpl_3(const void* const& key, void* const& value);
};

void PointerTable::BSTScatterTableBase_SetAtImpl_3(const void* const& key, void* const& value)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC(&hashValue, key, 0);
    const uint32_t hash = hashValue;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, &inserted))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_141bc2970

// @f4 0x141bc29f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<B   bstscattertable.h:1077
namespace f4m_141bc2a00 {
struct HashMap_141bc2a00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141bc2a00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_141bc2a00* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_141bc2a00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_141bc2a00
