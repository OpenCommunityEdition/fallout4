#include "f4_common.h"
#include "NiAVObject.h"
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x1412c3fd0
// BSTScatterTableDefaultKVStorage<BSFixedStringCS,char>::BSTScatterTableDefaultKVStorage<BSFixedStringCS,char>   bstscattertable.h:1611
namespace f4m_1412c3fe0 {
void BSFixedStringCS_ctor_2(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableDefaultKVStorage_ctor(char* p0, void* p1, char* p2)
{
    BSFixedStringCS_ctor_2(p0);
    uint8_t v2 = *reinterpret_cast<uint8_t*>(p2);
    *reinterpret_cast<uint8_t*>((p0 + 0x8)) = v2;
    return p0;
}
}   // namespace f4m_1412c3fe0

// @f4 0x1412c4000
// BSTScatterTableEntry<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_1412c4010 {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
};

void BSFixedStringCS_ctor_2(Object*, unsigned __int64);

Object* BSTScatterTableEntry_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3)
{
	BSFixedStringCS_ctor_2(apThis, auiArg2);
	apThis->u8 = (unsigned char)apArg3->u0;
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace f4m_1412c4010

// @f4 0x1412c4dd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSF   bstscattertable.h:209
namespace f4m_1412c4de0 {
struct TargetObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
    uint8_t unknown009[7];
    void* unknown010;
};

void BSFixedStringCS_ctor_2(TargetObject* object, void* data);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void* data, uint8_t* source)
{
    if (object == NULL)
        return;
    BSFixedStringCS_ctor_2(object, data);
    uint8_t byte = *source;
    object->unknown010 = value;
    object->unknown008 = byte;
}
}   // namespace f4m_1412c4de0

// @f4 0x1412c4f60
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:1133
namespace f4m_1412c4f70 {
// BSTScatterTableBase_GetAtImpl: looks a 64-bit key up in a scatter table of one-byte values; when it is there, copies its value out.
// Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned char uint8_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint8_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, uint8_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl(const uint64_t& key, uint8_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1412c4f70

// @f4 0x1412c5410
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS,char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStringCS>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:1077
namespace f4m_1412c5420 {
struct HashMap_1412c5420
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1412c5420* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1412c5420* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1412c5420* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1412c5420
