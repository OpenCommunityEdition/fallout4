#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <stdint.h>
#include "BSTArray.h"
#include <type_traits>
#include <stdlib.h>
#include <windows.h>
#include <emmintrin.h>
#include <memory>
#include <functional>
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <stddef.h>

// @f4 0x142751600
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,   bstscattertable.h:1505
namespace f4m_142751610 {
struct MappingValue;

struct MappingEntry
{
    uint32_t key;
    MappingValue* value;
    MappingEntry* chain;
};

struct MappingTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeSearchStart;
    MappingEntry* endOfChain;
    void* allocator;
    MappingEntry* entries;
};

struct MappingCollection
{
    void* dispatch;
    MappingTable table;
};

struct CopyDestination
{
    MappingCollection* collection;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(MappingTable* table, MappingEntry* buckets, uint32_t hash,
                   const uint32_t* key, MappingValue* const* value, bool* inserted);
void BSTScatterTableBase_Rehash(MappingTable* table);

struct MappingIterator
{
    MappingEntry* entry;
    MappingEntry* bound;

    explicit MappingIterator(const MappingTable& table) : entry(0), bound(0)
    {
        if (table.entries)
        {
            entry = table.entries;
            bound = entry + table.capacity;
            SkipEmpty();
        }
    }

    void SkipEmpty()
    {
        bool occupied = false;
        while (!occupied && entry < bound)
        {
            if (entry->chain)
                occupied = true;
            else
                ++entry;
        }
    }

    void Advance()
    {
        do
        {
            ++entry;
        } while (entry < bound && !entry->chain);
    }
};

inline void CopyMapping(const CopyDestination& destination, const MappingEntry& entry)
{
    MappingTable& table = destination.collection->table;
    MappingValue* const& value = entry.value;
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, entry.key, 0);
    const uint32_t hash = computedHash;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(&table, table.entries, hash, &entry.key, &value, &inserted))
    {
        BSTScatterTableBase_Rehash(&table);
    }
}

void BSTScatterTableBase_ForEachImpl_5(const MappingTable* source, const CopyDestination* destination)
{
    MappingIterator first(*source);
    const MappingEntry* last = source->entries ? source->entries + source->capacity : 0;
    for (; first.entry != last; first.Advance())
    {
        CopyMapping(*destination, *first.entry);
    }
}
}   // namespace f4m_142751610

// @f4 0x14275ddf0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrus   bsthashmap.h:435
namespace f4m_14275de00 {
void BSTScatterTableBase_SetAtImpl_12(void*);

int BSTHashMapBase_CopyKV_op_call(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_12(v1);
    return 1;
}
}   // namespace f4m_14275de00

// @f4 0x142764570
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrus   bsthashmap.h:361
namespace f4m_142764580 {
void** BSTHashMapBase_End(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_142764580

// @f4 0x1427645a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScrapScatterTable<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerI   bsthashmap.h:361
namespace f4m_1427645b0 {
void** BSTHashMapBase_End_2(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_1427645b0

// @f4 0x1427645d0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTDefaultScatterTable<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>   bsthashmap.h:361
namespace f4m_1427645e0 {
struct Entry_1427645e0 {
    char data[0x20];
};
struct Range_1427645e0 {
    Entry_1427645e0* first;
    Entry_1427645e0* last;
};
struct Object_1427645e0 {
    char pad00[0xc];
    uint32_t count;             // 0C
    char pad10[0x18];
    Entry_1427645e0* entries;   // 28
};

// The empty range at the end of the entries (both null when there are none).
Range_1427645e0* BSTHashMapBase_End_3(Object_1427645e0* object, Range_1427645e0* range)
{
    Entry_1427645e0* entries = object->entries;
    if (entries) {
        Entry_1427645e0* end = entries + object->count;
        range->first = end;
        range->last = end;
        return range;
    }
    range->first = 0;
    range->last = 0;
    return range;
}
}   // namespace f4m_1427645e0

// @f4 0x142764820
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTDefaultScatterTable<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>   bsthashmap.h:378
namespace f4m_142764830 {
void BSTScatterTableBase_FindImpl(void*, void*);

void* BSTHashMapBase_Find(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_FindImpl(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_142764830

// @f4 0x1427684d0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,unsigned int,BSTDefaultScatterTable<BSFixedString,unsigned int> > >::QSize   bsthashmap.h:309
namespace f4m_1427684e0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_2(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1427684e0

// @f4 0x1427684e0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<BSScript::ObjectTypeInfo,B   bsthashmap.h:309
namespace f4m_1427684f0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_3(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1427684f0

// @f4 0x1427684f0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<BSScript::StructTypeInfo,B   bsthashmap.h:309
namespace f4m_142768500 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_4(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142768500

// @f4 0x142768510
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTDefaultScatterTable<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>   bsthashmap.h:309
namespace f4m_142768520 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_6(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142768520

// @f4 0x142769960
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrus   bsthashmap.h:238
namespace f4m_142769970 {
struct UnkMap_142769970
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_142769970
{
    uint64_t unk00;
    UnkMap_142769970 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_142769970* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_142769970* a_this, const uint32_t* a_key)
{
    UnkMap_142769970* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_142769970

// @f4 0x1427699b0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTDefaultScatterTable<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>   bsthashmap.h:238
namespace f4m_1427699c0 {
struct UnkTable_1427699c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1427699c0
{
    uint64_t unk00;
    UnkTable_1427699c0 table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_4(UnkTable_1427699c0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_2(UnkOwner_1427699c0* owner, uint64_t* key)
{
    UnkTable_1427699c0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_4(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1427699c0

// @f4 0x142769b20
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrus   bsthashmap.h:410
namespace f4m_142769b30 {
void BSTScatterTableBase_RemoveAtImpl(void*, void*);

void* BSTHashMapBase_RemoveAt(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_142769b30

// @f4 0x142769b40
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrus   bsthashmap.h:228
namespace f4m_142769b50 {
// BSTHashMapBase_RemoveAt_2: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_142769b50
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_142769b50
{
	void*           vtbl;   // 00
	Table_142769b50 table;  // 08

	void BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value);
};
void Owner_142769b50::BSTHashMapBase_RemoveAt_2(const uint32_t& a_key, void* a_value)
{
	Table_142769b50* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_142769b50

// @f4 0x142769ba0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTDefaultScatterTable<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>   bsthashmap.h:410
namespace f4m_142769bb0 {
void BSTScatterTableBase_RemoveAtImpl_2(void*, void*);

void* BSTHashMapBase_RemoveAt_3(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_2(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_142769bb0

// @f4 0x142769bc0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>,BSTDefaultScatterTable<unsigned __int64,BSTSmallSharedArray<BSScript::Internal::AttachedScript>   bsthashmap.h:228
namespace f4m_142769bd0 {
// BSTHashMapBase_RemoveAt_4: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_142769bd0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_6(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_142769bd0
{
	void*           vtbl;   // 00
	Table_142769bd0 table;  // 08

	void BSTHashMapBase_RemoveAt_4(void* const& a_key, void* a_value);
};
void Owner_142769bd0::BSTHashMapBase_RemoveAt_4(void* const& a_key, void* a_value)
{
	Table_142769bd0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_6(t->entries, hash, a_key, value);
}
}   // namespace f4m_142769bd0
